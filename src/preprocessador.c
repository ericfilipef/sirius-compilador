#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preprocessador.h"

typedef enum { NORMAL, EM_TEXTO, COMENTARIO_LINHA, COMENTARIO_BLOCO } Estado;

/* byte de continuacao de um caractere UTF-8 multibyte */
static int eh_continuacao(unsigned char c)
{
    return (c & 0xC0) == 0x80;
}

char *preprocessar(const char *fonte, ResultadoPre *res)
{
    res->ok = 1;
    res->linha_erro = 0;
    res->mensagem[0] = '\0';

    size_t n = strlen(fonte);
    char *saida = malloc(n + 1);
    if (saida == NULL) {
        res->ok = 0;
        snprintf(res->mensagem, sizeof res->mensagem, "memoria insuficiente");
        return NULL;
    }

    size_t j = 0;
    int linha = 1;
    int linha_abertura = 0;
    Estado estado = NORMAL;

    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)fonte[i];

        switch (estado) {
        case NORMAL:
            if (c == '/' && fonte[i + 1] == '/') {
                saida[j++] = ' ';
                saida[j++] = ' ';
                i++;
                estado = COMENTARIO_LINHA;
            } else if (c == '/' && fonte[i + 1] == '*') {
                saida[j++] = ' ';
                saida[j++] = ' ';
                i++;
                linha_abertura = linha;
                estado = COMENTARIO_BLOCO;
            } else {
                saida[j++] = (char)c;
                if (c == '"') estado = EM_TEXTO;
                else if (c == '\n') linha++;
            }
            break;

        case EM_TEXTO:
            saida[j++] = (char)c;
            if (c == '"') {
                estado = NORMAL;
            } else if (c == '\n') {
                /* texto nao fechado: o lexico acusa o erro */
                linha++;
                estado = NORMAL;
            }
            break;

        case COMENTARIO_LINHA:
            if (c == '\n') {
                saida[j++] = '\n';
                linha++;
                estado = NORMAL;
            } else if (!eh_continuacao(c)) {
                saida[j++] = ' ';
            }
            break;

        case COMENTARIO_BLOCO:
            if (c == '\n') {
                saida[j++] = '\n';
                linha++;
            } else if (c == '*' && fonte[i + 1] == '/') {
                saida[j++] = ' ';
                saida[j++] = ' ';
                i++;
                estado = NORMAL;
            } else if (!eh_continuacao(c)) {
                saida[j++] = ' ';
            }
            break;
        }
    }

    if (estado == COMENTARIO_BLOCO) {
        free(saida);
        res->ok = 0;
        res->linha_erro = linha_abertura;
        snprintf(res->mensagem, sizeof res->mensagem,
                 "comentario de bloco nao fechado (aberto na linha %d)",
                 linha_abertura);
        return NULL;
    }

    saida[j] = '\0';
    return saida;
}

/* Percorre o texto linha a linha chamando o tratamento de cada uma. */
void imprimir_pre_formatado(const char *texto_pre)
{
    int numero = 1;
    const char *p = texto_pre;

    while (*p != '\0') {
        const char *fim = strchr(p, '\n');
        size_t tam = fim ? (size_t)(fim - p) : strlen(p);

        /* monta a linha colapsando espacos (fora de textos) */
        char *linha = malloc(tam + 1);
        if (linha == NULL) return;
        size_t k = 0;
        int em_texto = 0;
        int espaco_pendente = 0;
        for (size_t i = 0; i < tam; i++) {
            char c = p[i];
            if (em_texto) {
                linha[k++] = c;
                if (c == '"') em_texto = 0;
            } else if (c == ' ' || c == '\t') {
                espaco_pendente = 1;
            } else {
                if (espaco_pendente && k > 0) linha[k++] = ' ';
                espaco_pendente = 0;
                linha[k++] = c;
                if (c == '"') em_texto = 1;
            }
        }
        linha[k] = '\0';

        if (k > 0) printf("%3d | %s\n", numero, linha);
        free(linha);

        numero++;
        if (fim == NULL) break;
        p = fim + 1;
    }
}

void imprimir_numerado(const char *texto)
{
    int numero = 1;
    const char *p = texto;

    while (*p != '\0') {
        const char *fim = strchr(p, '\n');
        size_t tam = fim ? (size_t)(fim - p) : strlen(p);
        printf("%3d | %.*s\n", numero, (int)tam, p);
        numero++;
        if (fim == NULL) break;
        p = fim + 1;
    }
}
