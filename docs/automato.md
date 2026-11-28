# Autômatos da linguagem Sirius

Dois autômatos feitos à mão: o do **pré-processador** (roda primeiro) e o do **analisador léxico** (recebe o texto já sem comentários).

## 1. Pré-processador

Máquina de estados de [`src/preprocessador.c`](../src/preprocessador.c). Regra de ouro: o texto entregue ao léxico tem as **mesmas linhas e colunas** do original. Cada caractere de comentário vira **um espaço** e todo `\n` é mantido.

```mermaid
stateDiagram-v2
    [*] --> NORMAL
    NORMAL --> NORMAL: qualquer outro caractere (copia igual)
    NORMAL --> COMENTARIO_LINHA: barra barra (escreve 2 espacos)
    NORMAL --> COMENTARIO_BLOCO: barra asterisco (escreve 2 espacos)
    NORMAL --> EM_TEXTO: aspas (copia)
    EM_TEXTO --> EM_TEXTO: outro caractere (copia sem alterar)
    EM_TEXTO --> NORMAL: aspas (copia)
    EM_TEXTO --> NORMAL: quebra de linha (o lexico acusa texto nao fechado)
    COMENTARIO_LINHA --> COMENTARIO_LINHA: outro caractere (vira espaco)
    COMENTARIO_LINHA --> NORMAL: quebra de linha (mantida)
    COMENTARIO_BLOCO --> COMENTARIO_BLOCO: outro caractere (vira espaco, quebra de linha mantida)
    COMENTARIO_BLOCO --> NORMAL: asterisco barra (escreve 2 espacos)
    COMENTARIO_BLOCO --> ERRO: fim do arquivo
    ERRO --> [*]: comentario de bloco nao fechado
    NORMAL --> [*]: fim do arquivo
    EM_TEXTO --> [*]: fim do arquivo (o lexico acusa texto nao fechado)
    COMENTARIO_LINHA --> [*]: fim do arquivo
```

| Estado | O que faz |
|---|---|
| `NORMAL` | copia os caracteres; `//` e `/*` iniciam comentário (viram 2 espaços); `"` inicia texto |
| `EM_TEXTO` | copia tudo sem alterar, então comentário dentro de `"..."` é texto |
| `COMENTARIO_LINHA` | cada caractere vira espaço até o `\n`, que é mantido |
| `COMENTARIO_BLOCO` | cada caractere vira espaço, mas os `\n` são mantidos; `*/` fecha; fim do arquivo é erro |

Detalhes que importam:

- **UTF-8:** um acento ocupa 2 bytes, mas é 1 caractere. Os bytes de continuação (`(c & 0xC0) == 0x80`) não geram espaço extra, senão a coluna ficaria errada depois de um comentário com acento.
- **Comentário nunca gruda tokens:** `a/*x*/b` vira `a` + 5 espaços + `b`, ou seja, dois identificadores.
- **Divisão:** `a/b` continua sendo divisão. Só `//` e `/*` iniciam comentário.

## 2. Analisador léxico

Autômato de [`src/lexico.c`](../src/lexico.c). Cada estado aceita (gera o token) quando lê um caractere que não continua o lexema, sem consumi-lo. Os erros não param a análise: gravam um `TK_ERRO` e continuam.

```mermaid
stateDiagram-v2
    [*] --> INICIO
    INICIO --> INICIO: espaco, tab ou quebra de linha (pula)

    INICIO --> IDENT: letra ou sublinhado
    IDENT --> IDENT: letra, digito ou sublinhado
    IDENT --> ACEITA: outro (reservada ou identificador)
    IDENT --> ERRO: mais de 31 caracteres

    INICIO --> INTEIRO: digito
    INTEIRO --> INTEIRO: digito
    INTEIRO --> PONTO: ponto
    PONTO --> REAL: digito
    PONTO --> ERRO: outro (12 seguido de ponto)
    REAL --> REAL: digito
    INTEIRO --> ACEITA: outro
    REAL --> ACEITA: outro
    INTEIRO --> ERRO: letra ou sublinhado (12abc)
    REAL --> ERRO: letra, sublinhado ou ponto (3.4.5)

    INICIO --> TEXTO: aspas
    TEXTO --> TEXTO: qualquer, menos aspas e quebra de linha
    TEXTO --> ACEITA: aspas (ate 255 caracteres)
    TEXTO --> ERRO: quebra de linha, fim do arquivo ou mais de 255

    INICIO --> OPERADOR: igual, exclamacao, menor ou maior
    OPERADOR --> ACEITA: lookahead igual (2 caracteres)
    OPERADOR --> ACEITA: outro (1 caractere)
    OPERADOR --> ERRO: exclamacao sem igual

    INICIO --> ACEITA: mais, menos, vezes, divisao, resto ou delimitador
    INICIO --> ERRO: caractere invalido ou byte UTF-8

    ACEITA --> INICIO: grava o token
    ERRO --> INICIO: grava TK_ERRO e continua
    INICIO --> [*]: fim do arquivo (grava TK_FIM_ARQUIVO)
```

### Onde cada trecho está no código

| Parte do autômato | Trecho em `lexico.c` |
|---|---|
| `IDENT`: lê o lexema e só depois consulta a tabela de reservadas | [linha 127](../src/lexico.c#L127) |
| `INTEIRO`, `PONTO`, `REAL` e o erro de número mal formado | [linha 152](../src/lexico.c#L152) |
| `TEXTO`: texto não fechado e texto longo | [linha 183](../src/lexico.c#L183) |
| `OPERADOR`: lookahead de `==`, `!=`, `<=`, `>=` | [linha 225](../src/lexico.c#L225) |
| Caractere inválido e bytes de continuação UTF-8 | [linha 264](../src/lexico.c#L264) |

E do pré-processador, em `preprocessador.c`: `NORMAL` na [linha 37](../src/preprocessador.c#L37), `EM_TEXTO` na [56](../src/preprocessador.c#L56), `COMENTARIO_LINHA` na [67](../src/preprocessador.c#L67) e `COMENTARIO_BLOCO` na [77](../src/preprocessador.c#L77).
