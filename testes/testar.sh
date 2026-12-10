#!/bin/sh
# Compila o TP2 e compara a saída de cada caso com a esperada.
# Uso: sh testes/testar.sh   (a partir da pasta do TP)
cd "$(dirname "$0")/.." || exit 1
make -s -C TP all || exit 1
falhas=0
for entrada in testes/*.in; do
  esperado="${entrada%.in}.out"
  [ -f "$esperado" ] || continue
  if ./TP/bin/tp2.out < "$entrada" | diff -q - "$esperado" > /dev/null; then
    echo "ok     $entrada"
  else
    echo "FALHOU $entrada"
    falhas=$((falhas + 1))
  fi
done
[ "$falhas" -eq 0 ] && echo "todos os casos passaram" || { echo "$falhas caso(s) falharam"; exit 1; }
