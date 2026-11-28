#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivo.h"

static void avisar_extensao(const char *caminho)
{
    size_t n = strlen(caminho);
    if (n < 4 || strcmp(caminho + n - 4, ".sir") != 0) {
        printf("Aviso: '%s' nao tem a extensao .sir\n", caminho);
    }
}

char *ler_arquivo(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s'\n", caminho);
        return NULL;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        fprintf(stderr, "Erro: nao foi possivel abrir '%s'\n", caminho);
        return NULL;
    }
    long tamanho = ftell(f);
    rewind(f);
    if (tamanho < 0) {
        fclose(f);
        fprintf(stderr, "Erro: nao foi possivel abrir '%s'\n", caminho);
        return NULL;
    }

    char *bruto = malloc((size_t)tamanho + 1);
    if (bruto == NULL) {
        fclose(f);
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return NULL;
    }
    size_t lidos = fread(bruto, 1, (size_t)tamanho, f);
    fclose(f);
    bruto[lidos] = '\0';

    avisar_extensao(caminho);

    /* um byte nulo encerraria o texto no meio e o resto seria ignorado sem aviso
     * (tambem acontece com arquivos salvos em UTF-16) */
    const char *nulo = memchr(bruto, '\0', lidos);
    if (nulo != NULL) {
        int linha = 1;
        for (const char *p = bruto; p < nulo; p++) {
            if (*p == '\n') linha++;
        }
        printf("Erro: byte nulo na linha %d (o arquivo deve ser texto UTF-8)\n", linha);
        free(bruto);
        return NULL;
    }

    /* pula o BOM do UTF-8, se houver */
    size_t inicio = 0;
    if (lidos >= 3 && (unsigned char)bruto[0] == 0xEF &&
        (unsigned char)bruto[1] == 0xBB && (unsigned char)bruto[2] == 0xBF) {
        inicio = 3;
    }

    /* normaliza \r\n para \n (a copia nunca fica maior que o original) */
    char *saida = malloc(lidos - inicio + 1);
    if (saida == NULL) {
        free(bruto);
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return NULL;
    }
    size_t j = 0;
    for (size_t i = inicio; i < lidos; i++) {
        if (bruto[i] == '\r' && i + 1 < lidos && bruto[i + 1] == '\n') {
            continue;
        }
        saida[j++] = bruto[i];
    }
    saida[j] = '\0';

    free(bruto);
    return saida;
}
