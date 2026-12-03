#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivo.h"
#include "preprocessador.h"
#include "lexico.h"
#include "interpretador.h"

/* codigos de saida: 0 ok, 1 arquivo/pre-processamento, 2 lexico,
 * 3 sintatico, 4 semantico, 5 execucao */

#define USO "Uso: sirius <arquivo.sir> [--pre | --tokens | --arvore | --etapas]\n"

/* fases depois do lexico. O sintatico e o interpretador encerram o
 * programa sozinhos (codigos 3 e 5) quando encontram erro. */
static int analisar_e_executar(const ListaTokens *lista, int etapas, int so_arvore)
{
    if (etapas) printf("=== ETAPA 4: ANALISE SINTATICA ===\n");
    No *arvore = analisar_sintatico(lista);
    if (etapas || so_arvore) imprimir_arvore(arvore);
    if (so_arvore) {
        liberar_arvore(arvore);
        return 0;
    }

    if (etapas) printf("=== ETAPA 5: ANALISE SEMANTICA ===\n");
    Tabela tab = { .n = 0 };
    int codigo = 0;
    if (analisar_semantico(arvore, &tab) > 0) {
        codigo = 4;
    } else {
        if (etapas) {
            printf("Nenhum erro semantico. Variaveis:");
            for (int i = 0; i < tab.n; i++)
                printf(" %s (%s)", tab.itens[i].nome, tab.itens[i].real ? "real" : "inteiro");
            printf("\n=== ETAPA 6: EXECUCAO ===\n");
        }
        executar(arvore, &tab);
    }
    liberar_arvore(arvore);
    return codigo;
}

int main(int argc, char *argv[])
{
    /* stdout sem buffer: a ordem das mensagens fica estavel */
    setvbuf(stdout, NULL, _IONBF, 0);

    if (argc < 2) {
        printf(USO);
        return 1;
    }

    const char *modo = (argc >= 3) ? argv[2] : NULL;
    if (modo != NULL && strcmp(modo, "--pre") != 0 && strcmp(modo, "--tokens") != 0 &&
        strcmp(modo, "--arvore") != 0 && strcmp(modo, "--etapas") != 0) {
        printf("Opcao desconhecida: %s\n", modo);
        printf(USO);
        return 1;
    }

    char *fonte = ler_arquivo(argv[1]);
    if (fonte == NULL) {
        return 1;
    }

    int etapas = (modo != NULL && strcmp(modo, "--etapas") == 0);
    if (etapas) {
        printf("=== ETAPA 1: CODIGO ORIGINAL ===\n");
        imprimir_numerado(fonte);
    }

    ResultadoPre res;
    char *texto_pre = preprocessar(fonte, &res);
    if (texto_pre == NULL) {
        printf("[ERRO PREPROCESSADOR] %s\n", res.mensagem);
        free(fonte);
        return 1;
    }

    int codigo = 0;
    if (modo != NULL && strcmp(modo, "--pre") == 0) {
        printf("=== CODIGO PRE-PROCESSADO ===\n");
        imprimir_pre_formatado(texto_pre);
    } else if (etapas) {
        printf("=== ETAPA 2: CODIGO PRE-PROCESSADO ===\n");
        imprimir_pre_formatado(texto_pre);
        printf("=== ETAPA 3: ANALISE LEXICA ===\n");
        ListaTokens lista = analisar_lexico(texto_pre);
        imprimir_tokens(&lista);
        codigo = (lista.erros > 0) ? 2 : analisar_e_executar(&lista, 1, 0);
        liberar_tokens(&lista);
    } else if (modo != NULL && strcmp(modo, "--tokens") == 0) {
        ListaTokens lista = analisar_lexico(texto_pre);
        imprimir_tokens(&lista);
        if (lista.erros > 0) codigo = 2;
        liberar_tokens(&lista);
    } else {
        /* modo padrao (executa) ou --arvore (para depois do sintatico) */
        ListaTokens lista = analisar_lexico(texto_pre);
        int so_arvore = (modo != NULL);
        codigo = (lista.erros > 0) ? 2 : analisar_e_executar(&lista, 0, so_arvore);
        liberar_tokens(&lista);
    }

    free(texto_pre);
    free(fonte);
    return codigo;
}
