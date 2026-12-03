# Sirius

Linguagem imperativa em português, com pré-processador, analisadores léxico, sintático e semântico e um interpretador, tudo em C.

## 1. Visão geral

**Sirius** (a estrela mais brilhante do céu noturno, na constelação de Cão Maior) é uma linguagem imperativa, simples e em português, para ensinar lógica de programação. Ela tem variáveis inteiras e reais, entrada e saída, decisão (`se/senao`) e repetição (`enquanto`).

O projeto funciona como um **interpretador**: lê o arquivo `.sir`, pré-processa, divide em tokens, valida a gramática e a semântica e executa o programa.

- Extensão dos arquivos-fonte: `.sir`
- Executável: `sirius.exe`

### Principais comandos

| Comando | Sintaxe | Exemplo | O que faz |
|---|---|---|---|
| Programa | `programa <nome> { ... }` | `programa soma { ... }` | delimita o programa inteiro |
| Declaração | `inteiro <nomes>;` ou `real <nomes>;` | `inteiro n, i;` | cria uma ou mais variáveis do tipo indicado |
| Atribuição | `<variável> = <expressão>;` | `media = (nota1 + nota2) / 2;` | guarda na variável o valor da expressão |
| Entrada | `leia(<variável>);` | `leia(n);` | lê um valor digitado e guarda na variável |
| Saída | `escreva(<item>, ...);` | `escreva("Fatorial = ", resultado);` | mostra textos e valores na tela |
| Decisão | `se (<condição>) { ... } senao { ... }` | `se (media >= 6.0) { ... } senao { ... }` | executa um bloco ou o outro, conforme a condição |
| Repetição | `enquanto (<condição>) { ... }` | `enquanto (i <= 10) { ... }` | repete o bloco enquanto a condição for verdadeira |

As **expressões** usam os operadores `+ - * / %` e parênteses. As **condições** comparam valores com `== != < <= > >=`.

### Regras básicas

1. Todo programa começa com `programa <nome> {` e termina com `}`.
2. Toda variável é **declarada antes do uso**, com o tipo: `inteiro x;` ou `real media;`.
3. Todo comando termina com `;` (exceto os blocos `se`, `senao`, `enquanto`).
4. Blocos ficam entre `{` e `}`.
5. Maiúsculas e minúsculas são diferentes (`Idade` ≠ `idade`). Palavras reservadas são sempre minúsculas.
6. Identificador: começa com letra ou `_`, depois letras, dígitos ou `_`. No máximo 31 caracteres. Não aceita acento.
7. Número inteiro: `[0-9]+`. Número real: `[0-9]+\.[0-9]+` (ponto como separador, nunca vírgula).
8. Texto (string): entre aspas duplas, numa única linha, usado só no `escreva`. No máximo 255 caracteres.
9. Comentários: `// até o fim da linha` e `/* bloco, pode ter várias linhas */`.

### Regras implícitas

- **Não há número negativo literal:** `-5` são dois tokens, `TK_MENOS` + `TK_NUM_INTEIRO`. O sinal é tratado pelo analisador sintático.
- **Texto não tem sequência de escape:** `\"` e `\n` não são suportados. Uma `"` sempre fecha o texto.
- **Palavras reservadas** (inclusive `e`, `ou`, `senao`) **não podem ser nomes de variável.**
- **Limites:** identificador com no máximo 31 caracteres; texto com no máximo 255.
- **Codificação:** os arquivos devem ser UTF-8. O BOM (`EF BB BF`), se existir, é aceito e ignorado.
- **Tab conta como 1 coluna.** Editores mostram o tab com 4 ou 8 espaços, então a coluna do erro pode parecer "errada" visualmente. Recomendação: indentar os `.sir` com **espaços**.

### Palavras reservadas (10)

`programa`, `inteiro`, `real`, `se`, `senao`, `enquanto`, `leia`, `escreva`, `e`, `ou`

### Operadores e delimitadores

| Símbolo | Token | Categoria |
|---|---|---|
| `+ - * / %` | `TK_MAIS TK_MENOS TK_MULT TK_DIV TK_MOD` | operador aritmetico |
| `=` | `TK_ATRIB` | atribuicao |
| `== != < <= > >=` | `TK_IGUAL TK_DIFERENTE TK_MENOR TK_MENOR_IGUAL TK_MAIOR TK_MAIOR_IGUAL` | operador relacional |
| `; , ( ) { }` | `TK_PONTO_VIRGULA TK_VIRGULA TK_ABRE_PAR TK_FECHA_PAR TK_ABRE_CHAVE TK_FECHA_CHAVE` | delimitador |

### Exemplo

```
// Calcula a média de duas notas
programa media_aluno {
    real nota1;
    real nota2;
    real media;

    leia(nota1);
    leia(nota2);
    media = (nota1 + nota2) / 2;

    se (media >= 6.0) {
        escreva("Aprovado com media ", media);
    } senao {
        escreva("Reprovado com media ", media);
    }
}
```

Outros programas estão em [`exemplos/`](exemplos/).

## 2. Como compilar e executar

### Estrutura do projeto

```
sirius-compilador/
├── README.md               documentação do projeto
├── Makefile                compilação e testes
├── .gitignore              arquivos fora do repositório
├── src/                    código-fonte em C
│   ├── main.c              linha de comando
│   ├── arquivo.c/.h        leitura do arquivo .sir
│   ├── preprocessador.c/.h remoção de comentários
│   ├── token.h             tipos de token (contrato)
│   ├── lexico.c/.h         analisador léxico
│   ├── sintatico.c/.h      analisador sintático e árvore
│   ├── semantico.c/.h      regras semânticas e tabela de símbolos
│   └── interpretador.c/.h  execução do programa
├── exemplos/               programas válidos em Sirius
├── testes/                 cada teste: .sir, .esperado e .codigo
│   ├── preprocessador/
│   ├── lexico/
│   │   ├── validos/
│   │   └── invalidos/
│   ├── sintatico/
│   ├── semantico/
│   └── execucao/
├── scripts/
│   ├── testar.ps1          roda os testes (Windows)
│   └── testar.sh           roda os testes (Linux/macOS)
└── docs/
    └── automato.md         diagramas dos autômatos
```

### Compilação e execução

No Windows: `gcc` (MSYS2), `mingw32-make` e PowerShell. No Linux ou macOS: `gcc` e `make`.

```powershell
chcp 65001                 # para os acentos aparecerem certos no terminal
mingw32-make               # gera sirius.exe (meta: zero warnings)
```

Sem o `make`: `gcc -Wall -Wextra -std=c99 -o sirius.exe src/main.c src/arquivo.c src/preprocessador.c src/lexico.c src/sintatico.c src/semantico.c src/interpretador.c`.

```powershell
.\sirius.exe exemplos\02_media.sir            # modo padrao: analisa tudo e executa o programa
.\sirius.exe exemplos\02_media.sir --pre      # codigo pre-processado (com no de linha original)
.\sirius.exe exemplos\02_media.sir --tokens   # lista de tokens + resumo por categoria
.\sirius.exe exemplos\02_media.sir --arvore   # arvore sintatica (para antes do semantico)
.\sirius.exe exemplos\02_media.sir --etapas   # as 6 etapas em sequencia (demonstracao)
```

| Código de saída | Significado |
|---|---|
| `0` | sem erros |
| `1` | erro de arquivo ou de pré-processamento |
| `2` | erro léxico |
| `3` | erro sintático |
| `4` | erro semântico |
| `5` | erro de execução (divisão por zero, leitura inválida) |

Todas as mensagens de diagnóstico saem no **stdout**, na mesma ordem da lista de tokens. Só os erros de sistema (`Erro: nao foi possivel abrir '...'` e `Erro: memoria insuficiente`) vão para o **stderr**.

No Linux é igual, trocando `mingw32-make` por `make` e `.\sirius.exe` por `./sirius.exe`.

Sem flag, o programa passa por todas as fases e, se nenhuma acusar erro, executa. Cada fase só roda se a anterior passou: erro léxico para com código 2, sintático com 3, semântico com 4.

## 3. Pré-processamento

O pré-processador remove os comentários (`// ...` e `/* ... */`) antes do léxico. Ele é uma máquina de estados (`NORMAL`, `EM_TEXTO`, `COMENTARIO_LINHA`, `COMENTARIO_BLOCO`), desenhada em [`docs/automato.md`](docs/automato.md).

**Linha e coluna são preservadas.** O texto entregue ao léxico tem as mesmas linhas e colunas do original:

- cada caractere de comentário (inclusive `//`, `/*` e `*/`) vira **um espaço**;
- todos os `\n` são mantidos;
- nenhum espaço é colapsado e não há *trim*.

Assim, o pré-processador preserva as posições para os erros apontarem o lugar exato no fonte.

- **UTF-8:** um acento ocupa 2 bytes mas é 1 caractere. Os bytes de continuação não geram espaço extra, então `/* média */ x` mantém o `x` na coluna certa.
- **`a/*x*/b` não vira `ab`:** o comentário vira espaços, então saem dois identificadores.
- **Divisão:** `a/b` e `a / b` continuam sendo divisão. Só `//` e `/*` iniciam comentário.
- **Comentário dentro de texto não é comentário:** `"// isto e texto"` fica intacto.
- **`--pre` vs. texto do léxico:** a exibição do `--pre` colapsa espaços, troca tab por espaço, faz *trim* e omite linhas vazias, mas mostra o número da linha **original**. Isso é só visual; o texto que vai para o léxico não é alterado.
- **Erro:** comentário de bloco sem fechar gera `[ERRO PREPROCESSADOR] comentario de bloco nao fechado (aberto na linha N)` e código de saída 1.

## 4. Tokens

Os padrões estão em forma de expressão regular.

### Palavras reservadas

| Token | Categoria | Lexema | Exemplo |
|---|---|---|---|
| `TK_PROGRAMA` | palavra reservada | `programa` | `programa soma {` |
| `TK_INTEIRO` | palavra reservada | `inteiro` | `inteiro x;` |
| `TK_REAL` | palavra reservada | `real` | `real media;` |
| `TK_SE` | palavra reservada | `se` | `se (x > 0)` |
| `TK_SENAO` | palavra reservada | `senao` | `} senao {` |
| `TK_ENQUANTO` | palavra reservada | `enquanto` | `enquanto (i <= 10)` |
| `TK_LEIA` | palavra reservada | `leia` | `leia(n);` |
| `TK_ESCREVA` | palavra reservada | `escreva` | `escreva("oi");` |
| `TK_E` | palavra reservada | `e` | `a e b` |
| `TK_OU` | palavra reservada | `ou` | `a ou b` |

A palavra reservada é decidida **depois** de ler o identificador inteiro, consultando uma tabela. Por isso `senaoX` é identificador e não `senao`.

### Identificadores e literais

| Token | Categoria | Padrão | Exemplo |
|---|---|---|---|
| `TK_IDENTIFICADOR` | identificador | `[a-zA-Z_][a-zA-Z0-9_]{0,30}` | `nota1`, `_temp`, `Media` |
| `TK_NUM_INTEIRO` | numero inteiro | `[0-9]+` | `0`, `42` |
| `TK_NUM_REAL` | numero real | `[0-9]+\.[0-9]+` | `3.14`, `10.0` |
| `TK_TEXTO` | texto | `"[^"\n]{0,255}"` (lexema sem as aspas) | `"Ola, mundo!"` |

`-5` não é um literal: são dois tokens, `TK_MENOS` e `TK_NUM_INTEIRO`.

### Operadores

| Token | Categoria | Lexema | Exemplo |
|---|---|---|---|
| `TK_MAIS` `TK_MENOS` `TK_MULT` `TK_DIV` `TK_MOD` | operador aritmetico | `+ - * / %` | `a + b` |
| `TK_ATRIB` | atribuicao | `=` | `x = 1;` |
| `TK_IGUAL` `TK_DIFERENTE` | operador relacional | `==` `!=` | `a == b` |
| `TK_MENOR` `TK_MENOR_IGUAL` `TK_MAIOR` `TK_MAIOR_IGUAL` | operador relacional | `<` `<=` `>` `>=` | `a <= b` |

Os de 2 caracteres são reconhecidos primeiro, com *lookahead* de um caractere.

### Delimitadores

| Token | Categoria | Lexema | Exemplo |
|---|---|---|---|
| `TK_PONTO_VIRGULA` `TK_VIRGULA` | delimitador | `;` `,` | `inteiro n, i;` |
| `TK_ABRE_PAR` `TK_FECHA_PAR` | delimitador | `(` `)` | `leia(n);` |
| `TK_ABRE_CHAVE` `TK_FECHA_CHAVE` | delimitador | `{` `}` | `senao { x = 0; }` |

### Controle

| Token | Categoria | Lexema | Exemplo |
|---|---|---|---|
| `TK_FIM_ARQUIVO` | fim | `EOF` (sempre o último token) | gerado depois do `}` que fecha o programa |
| `TK_ERRO` | erro | o trecho problemático (ver seção 5) | `@`, `3.4.5`, `é` |

## 5. Erros léxicos

O léxico **não para no primeiro erro**: grava um `TK_ERRO`, imprime a mensagem e continua, para mostrar todos os erros de uma vez. Formato:

```
[ERRO LEXICO] linha 4, coluna 9: caractere invalido '@'
```

| Erro | Exemplo | Mensagem |
|---|---|---|
| caractere inválido | `x = 10 @ 2;` | `caractere invalido '@'` |
| acento (UTF-8) | `inteiro média;` | `caractere invalido 'é'` (um único erro) |
| `!` sozinho | `a ! b` | `simbolo desconhecido '!' (voce quis dizer '!=' ?)` |
| número mal formado | `3.4.5`, `12.`, `12abc` | `numero mal formado '3.4.5'` |
| texto não fechado | `escreva("ola);` | `texto nao fechado` |
| texto longo (> 255) | texto com 256 caracteres ou mais | `texto muito longo (maximo 255 caracteres)` |
| identificador longo (> 31) | identificador com 32 caracteres | `identificador muito longo (maximo 31 caracteres)` |
| comentário não fechado | `/* sem fim` | `[ERRO PREPROCESSADOR] comentario de bloco nao fechado (aberto na linha N)` (código 1) |
| byte nulo no arquivo | arquivo salvo em UTF-16 | `Erro: byte nulo na linha N (o arquivo deve ser texto UTF-8)` (código 1) |

`3.4.5` é erro **léxico** e não sintático porque nenhum token da linguagem tem essa forma: o autômato do número não tem transição possível.

Na mensagem de um texto longo, o lexema do `TK_ERRO` guarda só os 40 primeiros caracteres seguidos de `...`.

## 6. Exemplo de transformação

Saída real do modo `--etapas` para um programa de 4 linhas, até a etapa 3 (as etapas 4 a 6 estão nas seções 11 a 13):

```
=== ETAPA 1: CODIGO ORIGINAL ===
  1 | programa soma {
  2 |     inteiro x; // contador
  3 |     x = 3 + 4;
  4 | }
=== ETAPA 2: CODIGO PRE-PROCESSADO ===
  1 | programa soma {
  2 | inteiro x;
  3 | x = 3 + 4;
  4 | }
=== ETAPA 3: ANALISE LEXICA ===
=== LISTA DE TOKENS ===
LIN  COL  TOKEN              CATEGORIA            LEXEMA
  1    1  TK_PROGRAMA        palavra reservada    programa
  1   10  TK_IDENTIFICADOR   identificador        soma
  1   15  TK_ABRE_CHAVE      delimitador          {
  2    5  TK_INTEIRO         palavra reservada    inteiro
  2   13  TK_IDENTIFICADOR   identificador        x
  2   14  TK_PONTO_VIRGULA   delimitador          ;
  3    5  TK_IDENTIFICADOR   identificador        x
  3    7  TK_ATRIB           atribuicao           =
  3    9  TK_NUM_INTEIRO     numero inteiro       3
  3   11  TK_MAIS            operador aritmetico  +
  3   13  TK_NUM_INTEIRO     numero inteiro       4
  3   14  TK_PONTO_VIRGULA   delimitador          ;
  4    1  TK_FECHA_CHAVE     delimitador          }
  4    1  TK_FIM_ARQUIVO     fim                  EOF
------------------------------------------------------------
Total: 14 tokens | 0 erros lexicos
Palavras reservadas: 2 | Identificadores: 3 | Numeros: 2 | Textos: 0 | Operadores: 2 | Delimitadores: 4 | Erros: 0
```

A coluna do `inteiro` é 5 porque a indentação original é preservada (na etapa 2 ela só some na exibição). Se a etapa 1 tiver erro de pré-processamento, o programa mostra só a etapa 1 e a mensagem, com código 1. Se houver erro léxico, mostra as 3 etapas, com os `[ERRO LEXICO]` dentro da etapa 3, e sai com código 2.

## 7. Diagramas

Os autômatos do pré-processador e do analisador léxico (Mermaid) estão em [`docs/automato.md`](docs/automato.md), com a indicação de onde cada trecho está no código.

## 8. Testes

```powershell
mingw32-make teste          # todas as suites
mingw32-make teste-pre      # so o pre-processador
mingw32-make teste-lexico   # so o lexico
mingw32-make teste-sintatico
mingw32-make teste-semantico
```

No Linux: `make teste-linux` (roda todas as suítes com `scripts/testar.sh`, sem precisar de PowerShell).

Cada teste tem três arquivos: `.sir` (entrada), `.esperado` (saída correta, conferida à mão) e `.codigo` (código de saída esperado). O script [`scripts/testar.ps1`](scripts/testar.ps1) compara a saída e o código. Os arquivos são UTF-8 sem BOM; a exceção é `lexico/validos/07_com_bom.sir`, que tem BOM de propósito.

| Suíte | Opção | O que testa |
|---|---|---|
| `testes/preprocessador/` (9) | `--pre` | comentário de linha e de bloco, numeração mantida, comentário dentro de texto, divisão, `a/*x*/b`, espaços e tabs, comentário não fechado (código 1), comentário com acento, byte nulo (código 1) |
| `testes/lexico/validos/` (11) | `--tokens` | reservadas, identificadores (caixa, `senaoX`), números, operadores, textos e comentários, programa completo, BOM, identificador de 31 caracteres, comentário entre tokens, coluna certa após comentário com acento, texto com 255 caracteres acentuados |
| `testes/lexico/invalidos/` (9) | `--tokens` | caractere inválido, símbolos, número mal formado, texto não fechado, comentário não fechado (código 1), identificador de 32, acento (um único erro), vários erros, texto longo |
| `testes/sintatico/` (10) | `--arvore` | 2 válidos (programa vazio, precedência de operadores) e 8 inválidos: falta `;`, falta `}` no fim do arquivo, expressão incompleta, comando que começa com número, `senao` sem `se`, sem `programa`, `(` sem fechar, palavra reservada como nome |
| `testes/semantico/` (5) | (nenhuma) | variável não declarada, declarada duas vezes, usada antes da declaração, vários erros juntos, e o mesmo programa do 01 corrigido, que executa |
| `testes/execucao/` (4) | (nenhuma) | divisão inteira, `%`, real, menos unário, `se`/`enquanto`, divisão por zero (código 5), `leia` sem entrada (código 5) |
| `exemplos/` (4) | `--tokens` | os 4 programas dão 0 erros léxicos e código 0 |

Para criar os `.esperado` de testes novos: `powershell -File scripts\testar.ps1 -Gerar`. O `-Gerar` não sobrescreve arquivos que já existem e **congela o que o programa faz hoje**: confira cada `.esperado` à mão.

## 9. Contrato para o analisador sintático

Esta seção foi escrita antes do sintático existir, para combinar a interface entre as fases. Os arquivos [`src/token.h`](src/token.h) e [`src/lexico.h`](src/lexico.h) **não mudam** depois de entregues.

```c
typedef struct {
    TipoToken tipo;
    char lexema[TAM_LEXEMA];  /* 1024 bytes: 255 caracteres UTF-8 (ate 4 bytes cada) + '\0' */
    int linha, coluna;        /* posicao no arquivo ORIGINAL (coluna conta caracteres) */
} Token;

typedef struct {
    Token *itens;
    int quantidade, capacidade;
    int erros;                /* n. de erros lexicos */
} ListaTokens;
```

```c
ListaTokens analisar_lexico(const char *codigo);   /* ultimo token e TK_FIM_ARQUIVO */
void imprimir_tokens(const ListaTokens *lista);
const char *nome_token(TipoToken t);                /* "TK_SE" */
const char *categoria_token(TipoToken t);           /* "palavra reservada" */
void liberar_tokens(ListaTokens *lista);
```

Regras:

- **`TK_ERRO`:** o `lexema` guarda o trecho problemático (`@`, `3.4.5`, `é`).
- **`TK_FIM_ARQUIVO`:** é sempre o último token, na linha do último código do arquivo e na **coluna 1** (linhas em branco e comentários no final são ignorados). Serve para mensagens como "esperado '}' no fim do arquivo (linha 16)". O lexema é `EOF`.
- **`TK_TEXTO`:** o lexema vem sem as aspas.
- **Números:** ficam só como texto. Converta com `atoi(tok.lexema)` ou `atof(tok.lexema)`.
- **Sinal:** não há número negativo literal. `-5` são `TK_MENOS` + `TK_NUM_INTEIRO`.
- **Limites:** identificador com no máximo 31 caracteres e texto com no máximo 255.
- **Posição:** a coluna conta caracteres (um acento conta 1) e o tab conta 1.
- **Memória:** a lista é liberada com `liberar_tokens()`. O buffer do pré-processador e o do arquivo são liberados no `main`.
- **Erros do léxico** já foram impressos no stdout quando `analisar_lexico` retorna; basta olhar `lista.erros`.

Ligação no `main.c` (modo padrão, sem flag):

```c
ListaTokens lista = analisar_lexico(texto_pre);
codigo = (lista.erros > 0) ? 2 : analisar_e_executar(&lista, 0, so_arvore);
liberar_tokens(&lista);
```

As mensagens do sintático e do semântico seguem o formato do léxico: `[ERRO X] linha L, coluna C: mensagem`.

## 10. Gramática (GLC)

Terminais entre aspas simples ou com o nome do token (`ID` = `TK_IDENTIFICADOR`, `NUM_INTEIRO`, `NUM_REAL`, `TEXTO`). `*` é "zero ou mais vezes" e `?` é "opcional"; usei essa notação estendida porque cada repetição vira um `while` no código, e fica fácil comparar os dois.

```
programa    -> 'programa' ID '{' comandos '}' FIM_ARQUIVO
comandos    -> comando comandos | ε
comando     -> declaracao | atribuicao | leitura | escrita | condicional | repeticao

declaracao  -> tipo ID (',' ID)* ';'
tipo        -> 'inteiro' | 'real'
atribuicao  -> ID '=' expressao ';'
leitura     -> 'leia' '(' ID ')' ';'
escrita     -> 'escreva' '(' item (',' item)* ')' ';'
item        -> TEXTO | expressao
condicional -> 'se' '(' expressao ')' bloco ('senao' bloco)?
repeticao   -> 'enquanto' '(' expressao ')' bloco
bloco       -> '{' comandos '}'

expressao   -> conjuncao ('ou' conjuncao)*
conjuncao   -> relacao ('e' relacao)*
relacao     -> soma (oprel soma)?
soma        -> termo (('+' | '-') termo)*
termo       -> fator (('*' | '/' | '%') fator)*
fator       -> NUM_INTEIRO | NUM_REAL | ID | '(' expressao ')' | '-' fator
oprel       -> '==' | '!=' | '<' | '<=' | '>' | '>='
```

A precedência sai da própria gramática: quanto mais embaixo a regra, mais forte o operador. Do mais fraco para o mais forte: `ou`, `e`, relacionais, `+ -`, `* / %` e o menos unário. Por isso `1 + 2 * 3` dá 7 e `x > 0 e x < 10 ou x == 20` agrupa como `((x > 0) e (x < 10)) ou (x == 20)`.

Algumas decisões:

- `relacao` aceita no máximo um operador relacional. `a < b < c` dá erro sintático, já que comparar o resultado de uma comparação quase sempre é engano.
- Condições e expressões aritméticas usam a mesma regra. Uma comparação vale 1 (verdadeiro) ou 0 (falso), como em C, então `x = a > b;` é válido.
- O número negativo entra aqui, pelo `'-' fator`. O léxico entrega `-5` como dois tokens (seção 9) e quem junta é o sintático.
- Declarações podem aparecer em qualquer ponto do bloco, não só no começo. A única exigência é vir antes do uso, e quem confere isso é o semântico.
- Não existe `senao se`. Para encadear, coloque um `se` dentro do bloco do `senao`.

## 11. Análise sintática

O analisador ([`src/sintatico.c`](src/sintatico.c)) é descendente recursivo: cada não-terminal da gramática virou uma função com o mesmo nome (`comando()`, `expressao()`, `termo()`...). Ele olha só o token atual para decidir a regra, então a gramática é LL(1). Os níveis de operador binário usam um laço `while`, que monta a árvore associativa à esquerda (`10 - 3 - 2` vira `(10 - 3) - 2`).

O resultado é uma árvore sintática, que o semântico e o interpretador percorrem depois. Os nós guardam um ponteiro para o token de origem, e é dali que saem a linha e a coluna das mensagens de erro. Para ver a árvore:

```
$ ./sirius.exe testes/sintatico/02_precedencia.sir --arvore
programa precedencia
  declara inteiro x
  atribui x
    -
      +
        1
        *
          2
          3
      *
        -
          4
          5
        - (negativo)
          6
  se
  ...
```

### Erros sintáticos

O sintático para no primeiro erro e sai com código 3. Diferente do léxico, aqui não dá para continuar com segurança: depois de um `;` faltando, os tokens seguintes perdem o contexto e o que vem são erros em cascata, que só confundem. A mensagem diz o que era esperado e o que apareceu:

```
[ERRO SINTATICO] linha 4, coluna 5: esperado ';', encontrado 'escreva'
```

| Situação | Exemplo | Mensagem |
|---|---|---|
| falta `;` | `x = 3 + 4` na linha anterior | `esperado ';', encontrado 'escreva'` |
| falta `}` | bloco sem fechar | `esperado '}', encontrado fim do arquivo` |
| expressão incompleta | `x = 3 + ;` | `esperado expressao, encontrado ';'` |
| comando inválido | `3 = x;` | `esperado comando, encontrado '3'` |
| `senao` solto | `senao { ... }` sem `se` antes | `esperado comando, encontrado 'senao'` |
| sem cabeçalho | arquivo começa com `inteiro x;` | `esperado 'programa', encontrado 'inteiro'` |
| parêntese aberto | `se (x > 0 {` | `esperado ')', encontrado '{'` |
| reservada como nome | `inteiro senao;` | `esperado identificador, encontrado 'senao'` |

Quando falta o `;`, o erro aponta o token seguinte, que muitas vezes está na linha de baixo. Nesse caso, olhe o fim da linha anterior.

## 12. Regra semântica

O semântico ([`src/semantico.c`](src/semantico.c)) percorre a árvore na ordem do texto e monta a tabela de símbolos (nome, tipo e linha da declaração). São duas regras:

1. **Variável não declarada.** Toda variável usada em atribuição, `leia` ou expressão precisa ter sido declarada antes, no texto.
2. **Variável declarada duas vezes.** Vale mesmo se o tipo for diferente.

Ao contrário do sintático, o semântico lista todos os erros antes de parar (código 4). Isso funciona porque a árvore já está completa e um erro não atrapalha a verificação do resto.

O programa abaixo é sintaticamente válido (passa no `--arvore`), mas é rejeitado:

```
programa teste {
    inteiro x;
    x = 10;
    y = x * 2;
}
```

```
[ERRO SEMANTICO] linha 4, coluna 5: variavel 'y' nao declarada
```

Com `inteiro x, y;` na linha 2 ([`testes/semantico/05_valido.sir`](testes/semantico/05_valido.sir)) ele passa e imprime `y = 20`.

A tabela é uma só para o programa inteiro, sem escopo por bloco: uma variável declarada dentro de um `se` continua visível depois dele.

## 13. Execução

O resultado final é a execução do programa. O interpretador ([`src/interpretador.c`](src/interpretador.c)) percorre a mesma árvore e guarda os valores na tabela de símbolos que o semântico montou.

- `inteiro` guarda só a parte inteira. `a = 9.9;` com `a` inteiro guarda 9 (corta para zero, como em C).
- Operação entre dois inteiros dá inteiro: `7 / 2` é 3. Se um dos lados for real, o resultado é real: `7.0 / 2` é 3.5.
- `%` trabalha com inteiros. Se receber um real, corta a parte decimal antes.
- `escreva` imprime os itens colados, sem espaço entre eles, e pula linha no final. Reais saem com duas casas (`7.50`).
- `leia` lê um número do teclado. Se a entrada não for número, ou acabar, dá erro de execução.
- `e` e `ou` param assim que sabem a resposta (curto-circuito).
- Variáveis começam valendo 0.

Erros de execução saem com código 5:

```
[ERRO EXECUCAO] linha 4, coluna 12: divisao por zero
[ERRO EXECUCAO] linha 4, coluna 10: valor invalido na leitura
```

Exemplo, com `exemplos/04_fatorial.sir`:

```
$ ./sirius.exe exemplos/04_fatorial.sir
Digite n: 
5
Fatorial = 120
```

O modo `--etapas` mostra tudo em sequência: código original, pré-processado, tokens, árvore, resultado do semântico (com as variáveis declaradas) e a execução.
