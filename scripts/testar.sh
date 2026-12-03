#!/bin/sh
# Versao Linux/macOS do testar.ps1: compara a saida e o codigo de cada .sir
# com o .esperado e o .codigo. Uso: sh scripts/testar.sh
cd "$(dirname "$0")/.." || exit 1
[ -x ./sirius.exe ] || { echo "sirius.exe nao encontrado. Rode 'make' primeiro."; exit 1; }

ok=0
total=0

suite() {  # $1 = pasta, $2 = opcao do sirius (vazio = executa)
    echo "== $1 =="
    for f in "$1"/*.sir; do
        base=${f%.sir}
        total=$((total + 1))
        saida=$(./sirius.exe "$f" $2 </dev/null)
        codigo=$?
        if [ "$saida" = "$(tr -d '\r' < "$base.esperado")" ] &&
           [ "$codigo" = "$(tr -d ' \r\n' < "$base.codigo")" ]; then
            echo "[OK]     ${f##*/}"
            ok=$((ok + 1))
        else
            echo "[FALHOU] ${f##*/} (codigo $codigo)"
        fi
    done
}

suite testes/preprocessador --pre
suite testes/lexico/validos --tokens
suite testes/lexico/invalidos --tokens
suite testes/sintatico --arvore
suite testes/semantico
suite testes/execucao

echo "== exemplos =="
for f in exemplos/*.sir; do
    total=$((total + 1))
    if ./sirius.exe "$f" --tokens | grep -q "| 0 erros lexicos"; then
        echo "[OK]     ${f##*/}"
        ok=$((ok + 1))
    else
        echo "[FALHOU] ${f##*/}"
    fi
done

echo
echo "TOTAL: $ok/$total passaram"
[ "$ok" = "$total" ]
