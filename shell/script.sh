#!/bin/bash
# Pipeline : code_SSP.m -> main.c -> s_omega_to_G.c -> projections_advanced.m
# Usage : chmod +x script.sh && ./script.sh
set -e
set -o pipefail

MATLAB=/usr/local/bin/matlab-2021b

ROOT="$(cd "$(dirname "$0")" && pwd)"
OUT="$ROOT/out"            # all intermediate files end up here
mkdir -p "$OUT"

# ---------- check files ----------
for f in data/SSP1-1.9_2015-2100.csv data/SSP2-4.5_2015-2100.csv \
         data/SSP3-7.0_2015-2100.csv data/SSP4-3.4_2015-2100.csv \
         data/SSP5-8.5_2015-2100.csv read_data/code_SSP.m \
         read_data/projections_advanced.m src/main.c \
         src/s_omega_to_G.c src/pCO2_to_omega_ar.c src/pCO2_to_omega_ar.h; do
    [ -f "$ROOT/$f" ] || { echo "ERREUR : fichier introuvable : $f" >&2; exit 1; }
done

# ---------- compilation ----------
echo "[0/4] Compilation des programmes C..."
gcc -Wall -O2 -o "$OUT/main" "$ROOT/src/main.c" "$ROOT/src/pCO2_to_omega_ar.c" -lm
gcc -Wall -O2 -o "$OUT/s_omega_to_G" "$ROOT/src/s_omega_to_G.c"

# the programs read/write CSV files in the current folder -> work in $OUT
cp "$ROOT"/data/SSP*.csv "$OUT"/
cd "$OUT"

echo "[1/4] MATLAB : code_SSP -> pCO2s.csv"
"$MATLAB" -batch "addpath('$ROOT/read_data'); code_SSP"

echo "[2/4] C : main (pCO2s.csv -> omegas.csv)"
./main

echo "[3/4] C : s_omega_to_G (omegas.csv -> Gs.csv)"
./s_omega_to_G

echo "[4/4] MATLAB : projections_advanced (Gs.csv -> graphe)"
"$MATLAB" -r "addpath('$ROOT/read_data'); projections_advanced"

echo "Termine. Fichiers intermediaires dans : $OUT/"