#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexico.h"

#define MAX_IDENT 31
#define MAX_TEXTO 255
#define PREVIA_TEXTO 40   /* caracteres mostrados de um texto longo demais */

/* ---------- tabelas ---------- */

typedef struct { const char *palavra; TipoToken tipo; } Reservada;

static const Reservada reservadas[] = {
    { "programa", TK_PROGRAMA }, { "inteiro", TK_INTEIRO }, { "real", TK_REAL },
    { "se", TK_SE },             { "senao", TK_SENAO },     { "enquanto", TK_ENQUANTO },
    { "leia", TK_LEIA },         { "escreva", TK_ESCREVA }, { "e", TK_E },
    { "ou", TK_OU }
};

/* mesma ordem do enum TipoToken */
static const char *nomes[] = {
    "TK_PROGRAMA", "TK_INTEIRO", "TK_REAL", "TK_SE", "TK_SENAO", "TK_ENQUANTO",
    "TK_LEIA", "TK_ESCREVA", "TK_E", "TK_OU",
    "TK_IDENTIFICADOR", "TK_NUM_INTEIRO", "TK_NUM_REAL", "TK_TEXTO",
    "TK_MAIS", "TK_MENOS", "TK_MULT", "TK_DIV", "TK_MOD", "TK_ATRIB",
    "TK_IGUAL", "TK_DIFERENTE", "TK_MENOR", "TK_MENOR_IGUAL", "TK_MAIOR", "TK_MAIOR_IGUAL",
    "TK_PONTO_VIRGULA", "TK_VIRGULA", "TK_ABRE_PAR", "TK_FECHA_PAR", "TK_ABRE_CHAVE", "TK_FECHA_CHAVE",
    "TK_FIM_ARQUIVO", "TK_ERRO"
};

const char *nome_token(TipoToken t)
{
    return nomes[t];
}

const char *categoria_token(TipoToken t)
{
    if (t <= TK_OU) return "palavra reservada";
    if (t == TK_IDENTIFICADOR) return "identificador";
    if (t == TK_NUM_INTEIRO) return "numero inteiro";
    if (t == TK_NUM_REAL) return "numero real";
    if (t == TK_TEXTO) return "texto";
    if (t >= TK_MAIS && t <= TK_MOD) return "operador aritmetico";
    if (t == TK_ATRIB) return "atribuicao";
    if (t >= TK_IGUAL && t <= TK_MAIOR_IGUAL) return "operador relacional";
    if (t >= TK_PONTO_VIRGULA && t <= TK_FECHA_CHAVE) return "delimitador";
    if (t == TK_FIM_ARQUIVO) return "fim";
    return "erro";
}

/* ---------- classificacao ---------- */

static int eh_letra(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
static int eh_digito(int c) { return c >= '0' && c <= '9'; }
static int eh_continuacao(unsigned char c) { return (c & 0xC0) == 0x80; }

/* ---------- lista ---------- */

static void adicionar(ListaTokens *l, TipoToken tipo, const char *lex, size_t tam,
                      int linha, int coluna)
{
    if (l->quantidade == l->capacidade) {
        int nova = l->capacidade ? l->capacidade * 2 : 64;
        Token *p = realloc(l->itens, (size_t)nova * sizeof(Token));
        if (p == NULL) {
            fprintf(stderr, "Erro: memoria insuficiente\n");
            exit(1);
        }
        l->itens = p;
        l->capacidade = nova;
    }
    Token *t = &l->itens[l->quantidade++];
    if (tam > TAM_LEXEMA - 1) {
        /* trecho grande demais: corta sem partir um caractere UTF-8 ao meio */
        tam = TAM_LEXEMA - 1;
        while (tam > 0 && eh_continuacao((unsigned char)lex[tam])) tam--;
    }
    t->tipo = tipo;
    memcpy(t->lexema, lex, tam);
    t->lexema[tam] = '\0';
    t->linha = linha;
    t->coluna = coluna;
}

/* grava um TK_ERRO e imprime a mensagem (stdout, mesma ordem da lista) */
static void erro(ListaTokens *l, const char *lex, size_t tam, int linha, int coluna,
                 const char *fmt, const char *arg)
{
    adicionar(l, TK_ERRO, lex, tam, linha, coluna);
    l->erros++;
    printf("[ERRO LEXICO] linha %d, coluna %d: ", linha, coluna);
    printf(fmt, arg);
    printf("\n");
}

/* ---------- analisador ---------- */

ListaTokens analisar_lexico(const char *codigo)
{
    ListaTokens lista = { NULL, 0, 0, 0 };
    size_t pos = 0;
    int linha = 1, coluna = 1;
    int ultima_linha = 1;   /* linha do ultimo caractere que nao e espaco */

    /* consome um byte mantendo linha/coluna; a coluna conta caracteres,
       entao so os bytes que nao sao de continuacao UTF-8 avancam a coluna */
#define AVANCAR() do { \
        unsigned char c_ = (unsigned char)codigo[pos++]; \
        if (c_ == '\n') { linha++; coluna = 1; } \
        else if (!eh_continuacao(c_)) coluna++; \
    } while (0)

    while (codigo[pos] != '\0') {
        unsigned char c = (unsigned char)codigo[pos];

        /* espacos */
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            AVANCAR();
            continue;
        }

        size_t ini = pos;
        int ini_linha = linha, ini_coluna = coluna;
        ultima_linha = ini_linha;

        /* identificador ou palavra reservada */
        if (eh_letra(c)) {
            int tam_chars = 0;
            while (eh_letra((unsigned char)codigo[pos]) || eh_digito((unsigned char)codigo[pos])) {
                AVANCAR();
                tam_chars++;
            }
            size_t tam = pos - ini;
            if (tam_chars > MAX_IDENT) {
                erro(&lista, codigo + ini, tam, ini_linha, ini_coluna,
                     "identificador muito longo (maximo %s caracteres)", "31");
                continue;
            }
            TipoToken tipo = TK_IDENTIFICADOR;
            for (size_t i = 0; i < sizeof reservadas / sizeof reservadas[0]; i++) {
                if (strlen(reservadas[i].palavra) == tam &&
                    strncmp(reservadas[i].palavra, codigo + ini, tam) == 0) {
                    tipo = reservadas[i].tipo;
                    break;
                }
            }
            adicionar(&lista, tipo, codigo + ini, tam, ini_linha, ini_coluna);
            continue;
        }

        /* numero */
        if (eh_digito(c)) {
            TipoToken tipo = TK_NUM_INTEIRO;
            while (eh_digito((unsigned char)codigo[pos])) AVANCAR();
            if (codigo[pos] == '.' && eh_digito((unsigned char)codigo[pos + 1])) {
                tipo = TK_NUM_REAL;
                AVANCAR();
                while (eh_digito((unsigned char)codigo[pos])) AVANCAR();
            }
            unsigned char prox = (unsigned char)codigo[pos];
            if (eh_letra(prox) || prox == '.') {
                /* 12abc, 3.4.5, 12. : consome o lexema inteiro */
                while (eh_letra((unsigned char)codigo[pos]) ||
                       eh_digito((unsigned char)codigo[pos]) || codigo[pos] == '.') {
                    AVANCAR();
                }
                {
                    char lex[TAM_LEXEMA];
                    size_t t = pos - ini;
                    if (t > TAM_LEXEMA - 1) t = TAM_LEXEMA - 1;
                    memcpy(lex, codigo + ini, t);
                    lex[t] = '\0';
                    erro(&lista, lex, t, ini_linha, ini_coluna,
                         "numero mal formado '%s'", lex);
                }
                continue;
            }
            adicionar(&lista, tipo, codigo + ini, pos - ini, ini_linha, ini_coluna);
            continue;
        }

        /* texto */
        if (c == '"') {
            AVANCAR();
            size_t ini_conteudo = pos;
            int chars = 0;
            while (codigo[pos] != '"' && codigo[pos] != '\n' && codigo[pos] != '\0') {
                if (!eh_continuacao((unsigned char)codigo[pos])) chars++;
                AVANCAR();
            }
            size_t tam = pos - ini_conteudo;
            if (codigo[pos] != '"') {
                erro(&lista, codigo + ini_conteudo, tam, ini_linha, ini_coluna,
                     "texto nao fechado%s", "");
                continue;
            }
            AVANCAR();  /* aspas finais */
            if (chars > MAX_TEXTO) {
                /* guarda so os primeiros 40 caracteres + "..." */
                char previa[TAM_LEXEMA];
                size_t b = 0;
                int n = 0;
                size_t limite = sizeof previa - 4;  /* sobra para "..." e '\0' */
                while (n < PREVIA_TEXTO && b < tam && b < limite) {
                    previa[b] = codigo[ini_conteudo + b];
                    b++;
                    n++;
                    while (b < tam && b < limite &&
                           eh_continuacao((unsigned char)codigo[ini_conteudo + b])) {
                        previa[b] = codigo[ini_conteudo + b];
                        b++;
                    }
                }
                previa[b] = '\0';
                strcat(previa, "...");
                erro(&lista, previa, strlen(previa), ini_linha, ini_coluna,
                     "texto muito longo (maximo %s caracteres)", "255");
                continue;
            }
            adicionar(&lista, TK_TEXTO, codigo + ini_conteudo, tam, ini_linha, ini_coluna);
            continue;
        }

        /* operadores e delimitadores */
        {
            TipoToken tipo = TK_ERRO;
            int tam = 1;
            char prox = codigo[pos + 1];
            switch (c) {
            case '+': tipo = TK_MAIS; break;
            case '-': tipo = TK_MENOS; break;
            case '*': tipo = TK_MULT; break;
            case '/': tipo = TK_DIV; break;
            case '%': tipo = TK_MOD; break;
            case ';': tipo = TK_PONTO_VIRGULA; break;
            case ',': tipo = TK_VIRGULA; break;
            case '(': tipo = TK_ABRE_PAR; break;
            case ')': tipo = TK_FECHA_PAR; break;
            case '{': tipo = TK_ABRE_CHAVE; break;
            case '}': tipo = TK_FECHA_CHAVE; break;
            case '=': if (prox == '=') { tipo = TK_IGUAL; tam = 2; } else tipo = TK_ATRIB; break;
            case '<': if (prox == '=') { tipo = TK_MENOR_IGUAL; tam = 2; } else tipo = TK_MENOR; break;
            case '>': if (prox == '=') { tipo = TK_MAIOR_IGUAL; tam = 2; } else tipo = TK_MAIOR; break;
            case '!':
                if (prox == '=') { tipo = TK_DIFERENTE; tam = 2; }
                break;
            default: break;
            }

            if (tipo != TK_ERRO) {
                for (int i = 0; i < tam; i++) AVANCAR();
                adicionar(&lista, tipo, codigo + ini, (size_t)tam, ini_linha, ini_coluna);
                continue;
            }

            if (c == '!') {
                AVANCAR();
                erro(&lista, "!", 1, ini_linha, ini_coluna,
                     "simbolo desconhecido '!' (voce quis dizer '!=' ?)%s", "");
                continue;
            }

            /* caractere invalido; byte >= 0x80 leva junto os bytes de continuacao */
            AVANCAR();
            while (eh_continuacao((unsigned char)codigo[pos])) AVANCAR();
            {
                char lex[8];
                size_t t = pos - ini;
                if (t > sizeof lex - 1) t = sizeof lex - 1;
                memcpy(lex, codigo + ini, t);
                lex[t] = '\0';
                erro(&lista, lex, t, ini_linha, ini_coluna, "caractere invalido '%s'", lex);
            }
        }
    }
#undef AVANCAR

    adicionar(&lista, TK_FIM_ARQUIVO, "EOF", 3, ultima_linha, 1);
    return lista;
}

/* ---------- saida ---------- */

void imprimir_tokens(const ListaTokens *lista)
{
    int reservadas_n = 0, ident = 0, numeros = 0, textos = 0;
    int operadores = 0, delimitadores = 0, erros = 0;

    printf("=== LISTA DE TOKENS ===\n");
    printf("LIN  COL  TOKEN              CATEGORIA            LEXEMA\n");
    for (int i = 0; i < lista->quantidade; i++) {
        const Token *t = &lista->itens[i];
        printf("%3d  %3d  %-18s %-20s %s\n", t->linha, t->coluna,
               nome_token(t->tipo), categoria_token(t->tipo), t->lexema);

        if (t->tipo <= TK_OU) reservadas_n++;
        else if (t->tipo == TK_IDENTIFICADOR) ident++;
        else if (t->tipo == TK_NUM_INTEIRO || t->tipo == TK_NUM_REAL) numeros++;
        else if (t->tipo == TK_TEXTO) textos++;
        else if (t->tipo >= TK_MAIS && t->tipo <= TK_MAIOR_IGUAL) operadores++;
        else if (t->tipo >= TK_PONTO_VIRGULA && t->tipo <= TK_FECHA_CHAVE) delimitadores++;
        else if (t->tipo == TK_ERRO) erros++;
    }
    printf("------------------------------------------------------------\n");
    printf("Total: %d tokens | %d erros lexicos\n", lista->quantidade, lista->erros);
    printf("Palavras reservadas: %d | Identificadores: %d | Numeros: %d | Textos: %d | "
           "Operadores: %d | Delimitadores: %d | Erros: %d\n",
           reservadas_n, ident, numeros, textos, operadores, delimitadores, erros);
}

void liberar_tokens(ListaTokens *lista)
{
    free(lista->itens);
    lista->itens = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
    lista->erros = 0;
}
