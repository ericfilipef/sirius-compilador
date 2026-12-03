#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantico.h"

static int erros;

static void erro(const Token *t, const char *fmt, const char *nome, int linha)
{
    printf("[ERRO SEMANTICO] linha %d, coluna %d: ", t->linha, t->coluna);
    printf(fmt, nome, linha);
    printf("\n");
    erros++;
}

Simbolo *buscar_simbolo(Tabela *tab, const char *nome)
{
    for (int i = 0; i < tab->n; i++)
        if (strcmp(tab->itens[i].nome, nome) == 0) return &tab->itens[i];
    return NULL;
}

/* variavel usada: precisa ter sido declarada antes, no texto do programa */
static void usa(Tabela *tab, const Token *t)
{
    if (buscar_simbolo(tab, t->lexema) == NULL)
        erro(t, "variavel '%s' nao declarada", t->lexema, 0);
}

static void verifica(Tabela *tab, const No *n)
{
    for (; n != NULL; n = n->prox) {
        switch (n->tipo) {
        case N_DECL: {
            Simbolo *s = buscar_simbolo(tab, n->tok->lexema);
            if (s != NULL) {
                erro(n->tok, "variavel '%s' ja declarada na linha %d", n->tok->lexema, s->linha);
            } else if (tab->n == MAX_SIMBOLOS) {
                printf("[ERRO SEMANTICO] mais de %d variaveis\n", MAX_SIMBOLOS);
                exit(4);
            } else {
                tab->itens[tab->n++] = (Simbolo){ n->tok->lexema, n->real, n->tok->linha, 0 };
            }
            break;
        }
        case N_ATRIB: usa(tab, n->tok); verifica(tab, n->a); break;
        case N_LEIA:  usa(tab, n->tok); break;
        case N_VAR:   usa(tab, n->tok); break;
        case N_ESCREVA:
        case N_NEGATIVO: verifica(tab, n->a); break;
        case N_SE:
        case N_ENQUANTO:
        case N_BINARIO:
            verifica(tab, n->a);
            verifica(tab, n->b);
            verifica(tab, n->c);
            break;
        default: break;  /* N_NUM, N_TEXTO */
        }
    }
}

int analisar_semantico(const No *raiz, Tabela *tab)
{
    erros = 0;
    verifica(tab, raiz->b);
    return erros;
}
