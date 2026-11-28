#ifndef ARQUIVO_H
#define ARQUIVO_H

/* Le o arquivo-fonte inteiro para um buffer terminado em '\0'.
 * - ignora o BOM do UTF-8 (EF BB BF), se existir;
 * - converte "\r\n" em "\n";
 * - avisa (sem falhar) se a extensao nao for .sir;
 * - recusa arquivos com byte nulo (ex.: salvos em UTF-16).
 * Retorna NULL em erro. A falha ao abrir vai para o stderr; o byte nulo, para
 * o stdout, como os demais diagnosticos. Quem chama libera com free(). */
char *ler_arquivo(const char *caminho);

#endif
