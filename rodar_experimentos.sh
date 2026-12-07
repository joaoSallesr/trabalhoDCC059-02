#!/bin/bash
# Uso: ./rodar_experimentos.sh <algoritmo> <alphas> <iter> <execucoes> <seed> [jobs]
# Ex.: ./rodar_experimentos.sh randomizado 0.01,0.03,0.05 30 10 1000 8
#
# Variável opcional: INSTANCES_DIR (padrão: instances)
# Saída: results_<algoritmo>.csv (CSVs parciais ficam em results/<algoritmo>/)

if [ $# -lt 5 ]; then
    sed -n '2,8p' "$0"
    exit 1
fi

ALG=$1
ALPHAS=$2
ITER=$3
RUNS=$4
SEED=$5
JOBS=${6:-$(nproc)}
DIR=${INSTANCES_DIR:-instances}
OUT=results/$ALG

rm -rf "$OUT" "results_$ALG.csv"
mkdir -p "$OUT"

# Instâncias maiores primeiro, para equilibrar a carga entre os processos
find "$DIR" -name 'Spd_*.txt' -printf '%s %p\n' | sort -rn | cut -d' ' -f2- |
    xargs -P "$JOBS" -I{} sh -c \
        './main --instancia "$1" --algoritmo "$2" --alpha "$3" --iter "$4" --execucoes "$5" --seed "$6" --csv "$7/$(basename "$1" .txt).csv" > /dev/null' \
        _ {} "$ALG" "$ALPHAS" "$ITER" "$RUNS" "$SEED" "$OUT"

# Junta os CSVs parciais mantendo um único cabeçalho
FIRST=$(ls "$OUT"/*.csv 2>/dev/null | head -1)
if [ -z "$FIRST" ]; then
    echo "Nenhum resultado gerado"
    exit 1
fi
head -n 1 "$FIRST" > "results_$ALG.csv"
tail -q -n +2 "$OUT"/*.csv >> "results_$ALG.csv"

echo "Linhas: $(($(wc -l < "results_$ALG.csv") - 1)) | arquivo: results_$ALG.csv"