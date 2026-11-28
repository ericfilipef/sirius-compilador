#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivo.h"
#include "preprocessador.h"
#include "lexico.h"

/* codigos de saida: 0 ok, 1 arquivo/pre-processamento, 2 lexico */

int main(int argc, char *argv[])
{
    /* stdout sem buffer: a ordem das mensagens fica estavel */
    setvbuf(stdout, NULL, _IONBF, 0);

    if (argc < 2) {
        printf("Uso: sirius <arquivo.sir> [--pre | --tokens | --etapas]\n");
        return 1;
    }

    const char *modo = (argc >= 3) ? argv[2] : NULL;
    if (modo != NULL && strcmp(modo, "--pre") != 0 &&
        strcmp(modo, "--tokens") != 0 && strcmp(modo, "--etapas") != 0) {
        printf("Opcao desconhecida: %s\n", modo);
        printf("Uso: sirius <arquivo.sir> [--pre | --tokens | --etapas]\n");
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
        if (lista.erros > 0) codigo = 2;
        liberar_tokens(&lista);
    } else if (modo != NULL && strcmp(modo, "--tokens") == 0) {
        ListaTokens lista = analisar_lexico(texto_pre);
        imprimir_tokens(&lista);
        if (lista.erros > 0) codigo = 2;
        liberar_tokens(&lista);
    } else {
        /* modo padrao: analisa e, sem erros lexicos, segue para as proximas fases */
        ListaTokens lista = analisar_lexico(texto_pre);
        if (lista.erros > 0) {
            codigo = 2;
        } else {
            /* ponto de ligacao do analisador sintatico: analisar_sintatico(&lista) */
        }
        liberar_tokens(&lista);
    }

    free(texto_pre);
    free(fonte);
    return codigo;
}
