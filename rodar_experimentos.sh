#!/bin/bash
# Uso: ./rodar_experimentos.sh <algoritmo> <alphas> <iter> <execucoes> <seed> [jobs]
# Ex.: ./rodar_experimentos.sh randomizado 0.05,0.1,0.3 30 10 1000 8
#
# Reativo: ./rodar_experimentos.sh reativo 0.05,0.1,0.2,0.3,0.5 300 10 1000 8   (com BLOCK=40, padrão 40)
#
# Variáveis opcionais: INSTANCES_DIR (padrão: instances), BLOCK (tamanho do bloco do reativo, padrão 40)
# Saída: results_<algoritmo>.csv (CSVs parciais ficam em results/<algoritmo>/)

if [ $# -lt 5 ]; then
    sed -n '2,9p' "$0"
    exit 1
fi

ALG=$1
ALPHAS=$2
ITER=$3
RUNS=$4
SEED=$5
JOBS=${6:-$(nproc 2>/dev/null || sysctl -n hw.ncpu)}
DIR=${INSTANCES_DIR:-instances}
BLOCK=${BLOCK:-40}
OUT=results/$ALG

rm -rf "$OUT" "results_$ALG.csv"
mkdir -p "$OUT"

# Instâncias maiores primeiro, para equilibrar a carga entre os processos
find "$DIR" -name 'Spd_*.txt' -exec ls -S {} + |
    xargs -P "$JOBS" -I{} sh -c \
        './main --instancia "$1" --algoritmo "$2" --alpha "$3" --iter "$4" --execucoes "$5" --seed "$6" --bloco "$8" --csv "$7/$(basename "$1" .txt).csv" > /dev/null' \
        _ {} "$ALG" "$ALPHAS" "$ITER" "$RUNS" "$SEED" "$OUT" "$BLOCK"

# Junta os CSVs parciais mantendo um único cabeçalho
FIRST=$(ls "$OUT"/*.csv 2>/dev/null | head -1)
if [ -z "$FIRST" ]; then
    echo "Nenhum resultado gerado"
    exit 1
fi
head -n 1 "$FIRST" > "results_$ALG.csv"
tail -q -n +2 "$OUT"/*.csv >> "results_$ALG.csv"

echo "Linhas: $(($(wc -l < "results_$ALG.csv") - 1)) | arquivo: results_$ALG.csv"