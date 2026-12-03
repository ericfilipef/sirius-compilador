#include <stdio.h>
#include <stdlib.h>
#include "interpretador.h"

typedef struct {
    int real;
    double v;
} Valor;

static Tabela *tab;

static void erro(const Token *t, const char *msg)
{
    printf("[ERRO EXECUCAO] linha %d, coluna %d: %s\n", t->linha, t->coluna, msg);
    exit(5);
}

/* inteiro guarda so a parte inteira (trunca em direcao a zero, como em C) */
static double ajusta(int real, double v) { return real ? v : (double)(long long)v; }

static Valor avalia(const No *n)
{
    switch (n->tipo) {
    case N_NUM: return (Valor){ n->tok->tipo == TK_NUM_REAL, atof(n->tok->lexema) };
    case N_VAR: {
        Simbolo *s = buscar_simbolo(tab, n->tok->lexema);
        return (Valor){ s->real, s->valor };
    }
    case N_NEGATIVO: {
        Valor v = avalia(n->a);
        v.v = -v.v;
        return v;
    }
    default: break;  /* N_BINARIO */
    }

    TipoToken op = n->tok->tipo;
    Valor l = avalia(n->a);
    /* 'e' e 'ou' em curto-circuito; resultado logico e inteiro 0 ou 1 */
    if (op == TK_E && l.v == 0) return (Valor){ 0, 0 };
    if (op == TK_OU && l.v != 0) return (Valor){ 0, 1 };
    Valor r = avalia(n->b);
    int real = l.real || r.real;

    switch (op) {
    case TK_E:
    case TK_OU:            return (Valor){ 0, r.v != 0 };
    case TK_MAIS:          return (Valor){ real, l.v + r.v };
    case TK_MENOS:         return (Valor){ real, l.v - r.v };
    case TK_MULT:          return (Valor){ real, l.v * r.v };
    case TK_DIV:
        if (r.v == 0) erro(n->tok, "divisao por zero");
        return (Valor){ real, ajusta(real, l.v / r.v) };
    case TK_MOD:
        /* resto so faz sentido com inteiros: reais sao truncados antes */
        if ((long long)r.v == 0) erro(n->tok, "divisao por zero");
        return (Valor){ 0, (double)((long long)l.v % (long long)r.v) };
    case TK_IGUAL:         return (Valor){ 0, l.v == r.v };
    case TK_DIFERENTE:     return (Valor){ 0, l.v != r.v };
    case TK_MENOR:         return (Valor){ 0, l.v < r.v };
    case TK_MENOR_IGUAL:   return (Valor){ 0, l.v <= r.v };
    case TK_MAIOR:         return (Valor){ 0, l.v > r.v };
    default:               return (Valor){ 0, l.v >= r.v };  /* TK_MAIOR_IGUAL */
    }
}

static void imprime(Valor v)
{
    if (v.real) printf("%.2f", v.v);
    else printf("%lld", (long long)v.v);
}

static void executa(const No *n)
{
    for (; n != NULL; n = n->prox) {
        Simbolo *s = (n->tipo == N_DECL || n->tipo == N_ATRIB || n->tipo == N_LEIA)
                     ? buscar_simbolo(tab, n->tok->lexema) : NULL;
        switch (n->tipo) {
        case N_DECL:  s->valor = 0; break;
        case N_ATRIB: s->valor = ajusta(s->real, avalia(n->a).v); break;
        case N_LEIA: {
            double x;
            if (scanf("%lf", &x) != 1) erro(n->tok, "valor invalido na leitura");
            s->valor = ajusta(s->real, x);
            break;
        }
        case N_ESCREVA:
            for (const No *item = n->a; item != NULL; item = item->prox) {
                if (item->tipo == N_TEXTO) printf("%s", item->tok->lexema);
                else imprime(avalia(item));
            }
            printf("\n");
            break;
        case N_SE:
            if (avalia(n->a).v != 0) executa(n->b);
            else executa(n->c);
            break;
        case N_ENQUANTO:
            while (avalia(n->a).v != 0) executa(n->b);
            break;
        default: break;
        }
    }
}

void executar(const No *raiz, Tabela *t)
{
    tab = t;
    executa(raiz->b);
}
