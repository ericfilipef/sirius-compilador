#include <stdio.h>
#include <stdlib.h>
#include "sintatico.h"

/* Analisador descendente recursivo: uma funcao por nao-terminal da GLC
 * (ver README, secao 10). */

static const Token *tk;  /* vetor de tokens */
static int pos;          /* token atual */

/* como cada token aparece na mensagem "esperado ..." (mesma ordem do enum) */
static const char *descricao[] = {
    "'programa'", "'inteiro'", "'real'", "'se'", "'senao'", "'enquanto'",
    "'leia'", "'escreva'", "'e'", "'ou'",
    "identificador", "numero inteiro", "numero real", "texto",
    "'+'", "'-'", "'*'", "'/'", "'%'", "'='",
    "'=='", "'!='", "'<'", "'<='", "'>'", "'>='",
    "';'", "','", "'('", "')'", "'{'", "'}'",
    "fim do arquivo", "erro"
};

static void erro(const char *esperado)
{
    const Token *t = &tk[pos];
    printf("[ERRO SINTATICO] linha %d, coluna %d: esperado %s, encontrado ",
           t->linha, t->coluna, esperado);
    if (t->tipo == TK_FIM_ARQUIVO) printf("fim do arquivo\n");
    else if (t->tipo == TK_TEXTO) printf("texto \"%s\"\n", t->lexema);
    else printf("'%s'\n", t->lexema);
    exit(3);
}

static int ve(TipoToken tipo) { return tk[pos].tipo == tipo; }

static const Token *consome(TipoToken tipo)
{
    if (!ve(tipo)) erro(descricao[tipo]);
    return &tk[pos++];
}

static No *novo(TipoNo tipo, const Token *tok)
{
    No *n = calloc(1, sizeof(No));
    if (n == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        exit(1);
    }
    n->tipo = tipo;
    n->tok = tok;
    return n;
}

static No *expressao(void);

/* fator -> NUM_INTEIRO | NUM_REAL | ID | '(' expressao ')' | '-' fator */
static No *fator(void)
{
    if (ve(TK_NUM_INTEIRO) || ve(TK_NUM_REAL)) return novo(N_NUM, &tk[pos++]);
    if (ve(TK_IDENTIFICADOR)) return novo(N_VAR, &tk[pos++]);
    if (ve(TK_ABRE_PAR)) {
        pos++;
        No *n = expressao();
        consome(TK_FECHA_PAR);
        return n;
    }
    if (ve(TK_MENOS)) {
        No *n = novo(N_NEGATIVO, &tk[pos++]);
        n->a = fator();
        return n;
    }
    erro("expressao");
    return NULL;
}

/* monta a arvore de um nivel binario associativo a esquerda */
static No *binario(No *esq, No *(*prox_nivel)(void))
{
    No *n = novo(N_BINARIO, &tk[pos++]);
    n->a = esq;
    n->b = prox_nivel();
    return n;
}

/* termo -> fator (('*' | '/' | '%') fator)* */
static No *termo(void)
{
    No *n = fator();
    while (ve(TK_MULT) || ve(TK_DIV) || ve(TK_MOD)) n = binario(n, fator);
    return n;
}

/* soma -> termo (('+' | '-') termo)* */
static No *soma(void)
{
    No *n = termo();
    while (ve(TK_MAIS) || ve(TK_MENOS)) n = binario(n, termo);
    return n;
}

/* relacao -> soma (oprel soma)? */
static No *relacao(void)
{
    No *n = soma();
    TipoToken t = tk[pos].tipo;
    if (t >= TK_IGUAL && t <= TK_MAIOR_IGUAL) n = binario(n, soma);
    return n;
}

/* conjuncao -> relacao ('e' relacao)* */
static No *conjuncao(void)
{
    No *n = relacao();
    while (ve(TK_E)) n = binario(n, relacao);
    return n;
}

/* expressao -> conjuncao ('ou' conjuncao)* */
static No *expressao(void)
{
    No *n = conjuncao();
    while (ve(TK_OU)) n = binario(n, conjuncao);
    return n;
}

static No *comandos(void);

/* bloco -> '{' comandos '}' */
static No *bloco(void)
{
    consome(TK_ABRE_CHAVE);
    No *n = comandos();
    consome(TK_FECHA_CHAVE);
    return n;
}

/* condicao entre parenteses, usada por se e enquanto */
static No *condicao(void)
{
    consome(TK_ABRE_PAR);
    No *n = expressao();
    consome(TK_FECHA_PAR);
    return n;
}

/* comando -> declaracao | atribuicao | leitura | escrita | condicional | repeticao
 * Devolve uma lista (a declaracao 'inteiro a, b;' vira dois nos N_DECL). */
static No *comando(void)
{
    No *n;
    if (ve(TK_INTEIRO) || ve(TK_REAL)) {
        /* declaracao -> ('inteiro' | 'real') ID (',' ID)* ';' */
        int real = ve(TK_REAL);
        pos++;
        No *ultimo = n = novo(N_DECL, consome(TK_IDENTIFICADOR));
        n->real = real;
        while (ve(TK_VIRGULA)) {
            pos++;
            ultimo = ultimo->prox = novo(N_DECL, consome(TK_IDENTIFICADOR));
            ultimo->real = real;
        }
        consome(TK_PONTO_VIRGULA);
    } else if (ve(TK_IDENTIFICADOR)) {
        /* atribuicao -> ID '=' expressao ';' */
        n = novo(N_ATRIB, &tk[pos++]);
        consome(TK_ATRIB);
        n->a = expressao();
        consome(TK_PONTO_VIRGULA);
    } else if (ve(TK_LEIA)) {
        /* leitura -> 'leia' '(' ID ')' ';' */
        pos++;
        consome(TK_ABRE_PAR);
        n = novo(N_LEIA, consome(TK_IDENTIFICADOR));
        consome(TK_FECHA_PAR);
        consome(TK_PONTO_VIRGULA);
    } else if (ve(TK_ESCREVA)) {
        /* escrita -> 'escreva' '(' item (',' item)* ')' ';'    item -> TEXTO | expressao */
        n = novo(N_ESCREVA, &tk[pos++]);
        consome(TK_ABRE_PAR);
        No *item = n->a = ve(TK_TEXTO) ? novo(N_TEXTO, &tk[pos++]) : expressao();
        while (ve(TK_VIRGULA)) {
            pos++;
            item = item->prox = ve(TK_TEXTO) ? novo(N_TEXTO, &tk[pos++]) : expressao();
        }
        consome(TK_FECHA_PAR);
        consome(TK_PONTO_VIRGULA);
    } else if (ve(TK_SE)) {
        /* condicional -> 'se' '(' expressao ')' bloco ('senao' bloco)? */
        n = novo(N_SE, &tk[pos++]);
        n->a = condicao();
        n->b = bloco();
        if (ve(TK_SENAO)) {
            pos++;
            n->c = bloco();
        }
    } else if (ve(TK_ENQUANTO)) {
        /* repeticao -> 'enquanto' '(' expressao ')' bloco */
        n = novo(N_ENQUANTO, &tk[pos++]);
        n->a = condicao();
        n->b = bloco();
    } else {
        erro("comando");
        return NULL;
    }
    return n;
}

/* comandos -> comando comandos | vazio   (para no '}' ou no fim do arquivo) */
static No *comandos(void)
{
    No *inicio = NULL, **fim = &inicio;
    while (!ve(TK_FECHA_CHAVE) && !ve(TK_FIM_ARQUIVO)) {
        *fim = comando();
        while (*fim != NULL) fim = &(*fim)->prox;
    }
    return inicio;
}

/* programa -> 'programa' ID '{' comandos '}' FIM_ARQUIVO */
No *analisar_sintatico(const ListaTokens *lista)
{
    tk = lista->itens;
    pos = 0;
    consome(TK_PROGRAMA);
    No *raiz = novo(N_PROGRAMA, consome(TK_IDENTIFICADOR));
    raiz->b = bloco();
    consome(TK_FIM_ARQUIVO);
    return raiz;
}

static void recua(int nivel) { printf("%*s", nivel * 2, ""); }

static void imprimir_no(const No *n, int nivel);

static void imprimir_lista(const No *n, int nivel)
{
    for (; n != NULL; n = n->prox) imprimir_no(n, nivel);
}

static void imprimir_no(const No *n, int nivel)
{
    recua(nivel);
    switch (n->tipo) {
    case N_PROGRAMA: printf("programa %s\n", n->tok->lexema); imprimir_lista(n->b, nivel + 1); break;
    case N_DECL:     printf("declara %s %s\n", n->real ? "real" : "inteiro", n->tok->lexema); break;
    case N_ATRIB:    printf("atribui %s\n", n->tok->lexema); imprimir_no(n->a, nivel + 1); break;
    case N_LEIA:     printf("leia %s\n", n->tok->lexema); break;
    case N_ESCREVA:  printf("escreva\n"); imprimir_lista(n->a, nivel + 1); break;
    case N_SE:
        printf("se\n");
        imprimir_no(n->a, nivel + 1);
        recua(nivel + 1); printf("entao\n");
        imprimir_lista(n->b, nivel + 2);
        if (n->c != NULL) {
            recua(nivel + 1); printf("senao\n");
            imprimir_lista(n->c, nivel + 2);
        }
        break;
    case N_ENQUANTO:
        printf("enquanto\n");
        imprimir_no(n->a, nivel + 1);
        recua(nivel + 1); printf("faca\n");
        imprimir_lista(n->b, nivel + 2);
        break;
    case N_BINARIO:  printf("%s\n", n->tok->lexema); imprimir_no(n->a, nivel + 1); imprimir_no(n->b, nivel + 1); break;
    case N_NEGATIVO: printf("- (negativo)\n"); imprimir_no(n->a, nivel + 1); break;
    case N_TEXTO:    printf("\"%s\"\n", n->tok->lexema); break;
    default:         printf("%s\n", n->tok->lexema); break;  /* N_VAR, N_NUM */
    }
}

void imprimir_arvore(const No *raiz)
{
    imprimir_no(raiz, 0);
}

void liberar_arvore(No *no)
{
    while (no != NULL) {
        No *prox = no->prox;
        liberar_arvore(no->a);
        liberar_arvore(no->b);
        liberar_arvore(no->c);
        free(no);
        no = prox;
    }
}
