#ifndef LEXICO_H
#define LEXICO_H

#include "token.h"

/* Gera todos os tokens de uma vez; o ultimo e sempre TK_FIM_ARQUIVO.
 * 'codigo' e o texto ja pre-processado. Nao para no primeiro erro:
 * cada erro vira um TK_ERRO, e a mensagem e impressa no stdout. */
ListaTokens analisar_lexico(const char *codigo);

/* Tabela de tokens + resumo por categoria. */
void imprimir_tokens(const ListaTokens *lista);

const char *nome_token(TipoToken t);       /* "TK_SE" */
const char *categoria_token(TipoToken t);  /* "palavra reservada" */

/* Libera a memoria da lista. */
void liberar_tokens(ListaTokens *lista);

#endif
