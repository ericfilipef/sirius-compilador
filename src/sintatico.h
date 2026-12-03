#ifndef SINTATICO_H
#define SINTATICO_H

#include "token.h"

/* Nos da arvore sintatica. Comandos e itens do escreva formam listas
 * encadeadas por 'prox'.
 *   N_PROGRAMA  tok = nome,          b = comandos
 *   N_DECL      tok = variavel,      real = 1 se for 'real'
 *   N_ATRIB     tok = variavel,      a = expressao
 *   N_LEIA      tok = variavel
 *   N_ESCREVA   tok = 'escreva',     a = itens (N_TEXTO ou expressao)
 *   N_SE        tok = 'se',          a = condicao, b = entao, c = senao (ou NULL)
 *   N_ENQUANTO  tok = 'enquanto',    a = condicao, b = corpo
 *   N_BINARIO   tok = operador,      a = esquerda, b = direita
 *   N_NEGATIVO  tok = '-',           a = operando
 *   N_VAR, N_NUM, N_TEXTO  tok = o proprio token */
typedef enum {
    N_PROGRAMA, N_DECL, N_ATRIB, N_LEIA, N_ESCREVA, N_SE, N_ENQUANTO,
    N_BINARIO, N_NEGATIVO, N_VAR, N_NUM, N_TEXTO
} TipoNo;

typedef struct No {
    TipoNo tipo;
    const Token *tok;         /* aponta para a lista de tokens: libere a arvore antes dela */
    int real;
    struct No *a, *b, *c, *prox;
} No;

/* Para no primeiro erro: imprime [ERRO SINTATICO] e encerra com codigo 3. */
No *analisar_sintatico(const ListaTokens *lista);
void imprimir_arvore(const No *raiz);
void liberar_arvore(No *no);

#endif
