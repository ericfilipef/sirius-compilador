#ifndef INTERPRETADOR_H
#define INTERPRETADOR_H

#include "semantico.h"

/* Executa a arvore ja validada. Erro em tempo de execucao (divisao por
 * zero, leitura invalida) imprime [ERRO EXECUCAO] e encerra com codigo 5. */
void executar(const No *raiz, Tabela *tab);

#endif
