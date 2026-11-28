#ifndef TOKEN_H
#define TOKEN_H

/* ===== CONTRATO COM O ANALISADOR SINTATICO (nao mudar depois de entregar) =====
 *
 * - Em TK_ERRO, 'lexema' guarda o trecho problematico (ex.: @, 3.4.5, e-acento).
 *   Em TK_TEXTO, 'lexema' vem sem as aspas.
 * - O ultimo token e sempre TK_FIM_ARQUIVO, com a linha do ultimo codigo do
 *   arquivo e coluna 1 (linhas em branco e comentarios no final sao ignorados).
 * - Valores numericos ficam so como texto: use atoi(tok.lexema) ou atof(tok.lexema).
 * - linha e coluna se referem ao arquivo ORIGINAL; a coluna conta caracteres
 *   (um acento em UTF-8 conta 1) e o tab conta 1.
 * - Limites: identificador <= 31 caracteres, texto <= 255 caracteres.
 * - A memoria da lista e liberada com liberar_tokens(); o buffer do
 *   pre-processador e liberado no main.
 */

typedef enum {
    /* palavras reservadas */
    TK_PROGRAMA, TK_INTEIRO, TK_REAL, TK_SE, TK_SENAO, TK_ENQUANTO,
    TK_LEIA, TK_ESCREVA, TK_E, TK_OU,
    /* identificadores e literais */
    TK_IDENTIFICADOR, TK_NUM_INTEIRO, TK_NUM_REAL, TK_TEXTO,
    /* operadores */
    TK_MAIS, TK_MENOS, TK_MULT, TK_DIV, TK_MOD, TK_ATRIB,
    TK_IGUAL, TK_DIFERENTE, TK_MENOR, TK_MENOR_IGUAL, TK_MAIOR, TK_MAIOR_IGUAL,
    /* delimitadores */
    TK_PONTO_VIRGULA, TK_VIRGULA, TK_ABRE_PAR, TK_FECHA_PAR, TK_ABRE_CHAVE, TK_FECHA_CHAVE,
    /* controle */
    TK_FIM_ARQUIVO, TK_ERRO
} TipoToken;

/* tamanho em BYTES: 255 caracteres de ate 4 bytes cada (UTF-8) + '\0' */
#define TAM_LEXEMA 1024

typedef struct {
    TipoToken tipo;
    char lexema[TAM_LEXEMA];  /* texto original; em TK_TEXTO, sem as aspas;
                                 em TK_ERRO, o trecho problematico */
    int linha, coluna;        /* posicao no arquivo ORIGINAL (coluna conta caracteres) */
} Token;

typedef struct {
    Token *itens;
    int quantidade, capacidade;
    int erros;                /* n. de erros lexicos */
} ListaTokens;

#endif
