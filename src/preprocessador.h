#ifndef PREPROCESSADOR_H
#define PREPROCESSADOR_H

typedef struct {
    int ok;
    int linha_erro;
    char mensagem[128];
} ResultadoPre;

/* Remove os comentarios preservando linha E coluna:
 * cada caractere de comentario (inclusive os delimitadores) vira UM espaco
 * (bytes de continuacao UTF-8 nao geram espaco extra), os '\n' sao mantidos
 * e nada mais e alterado.
 * Retorna um buffer novo (liberar com free) ou NULL em erro, com res->ok = 0. */
char *preprocessar(const char *fonte, ResultadoPre *res);

/* Apenas para exibicao (--pre / --etapas): colapsa espacos, faz trim e omite
 * linhas vazias, mostrando o numero da linha original. */
void imprimir_pre_formatado(const char *texto_pre);

/* Exibe o texto com o numero de cada linha, sem alteracoes (etapa 1). */
void imprimir_numerado(const char *texto);

#endif
