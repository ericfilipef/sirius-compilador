#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "sintatico.h"

#define MAX_SIMBOLOS 256

typedef struct {
    const char *nome;
    int real;           /* 0 = inteiro, 1 = real */
    int linha;          /* onde foi declarada */
    double valor;       /* usado pelo interpretador */
} Simbolo;

typedef struct {
    Simbolo itens[MAX_SIMBOLOS];
    int n;
} Tabela;

/* Regras: variavel usada sem declarar e variavel declarada duas vezes.
 * Imprime todos os [ERRO SEMANTICO] e devolve quantos foram. */
int analisar_semantico(const No *raiz, Tabela *tab);

Simbolo *buscar_simbolo(Tabela *tab, const char *nome);

#endif
