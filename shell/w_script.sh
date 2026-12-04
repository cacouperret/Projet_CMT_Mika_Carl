#!/bin/bash
# Pipeline : code_SSP.m -> main.c -> w_omega_to_G.c -> projections.m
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
         data/SSP5-8.5_2015-2100.csv data/dataset.csv \
         read_data/w_ab_from_dataset.m read_data/code_SSP.m \
         read_data/projections.m src/main.c \
         src/w_omega_to_G.c src/pCO2_to_omega_ar.c src/pCO2_to_omega_ar.h; do
    [ -f "$ROOT/$f" ] || { echo "ERREUR : fichier introuvable : $f" >&2; exit 1; }
done

# ---------- compilation ----------
echo "[0/5] Compilation des programmes C..."
gcc -Wall -O2 -o "$OUT/main" "$ROOT/src/main.c" "$ROOT/src/pCO2_to_omega_ar.c" -lm
gcc -Wall -O2 -o "$OUT/w_omega_to_G" "$ROOT/src/w_omega_to_G.c"

# the programs read/write CSV files in the current folder -> work in $OUT
cp "$ROOT"/data/SSP*.csv "$ROOT"/data/dataset.csv "$OUT"/
cd "$OUT"

echo "[1/5] MATLAB : code_SSP -> pCO2s.csv"
"$MATLAB" -batch "addpath('$ROOT/read_data'); code_SSP"

echo "[2/5] C : main (pCO2s.csv -> omegas.csv)"
./main

echo "[3/5] MATLAB : w_ab_from_dataset (dataset.csv -> w_ab.csv)"
"$MATLAB" -batch "addpath('$ROOT/read_data'); w_ab_from_dataset"

echo "[4/5] C : w_omega_to_G (omegas.csv + w_ab.csv -> Gs.csv)"
./w_omega_to_G

echo "[5/5] MATLAB : projections (Gs.csv -> projections.png)"
"$MATLAB" -batch "addpath('$ROOT/read_data'); projections"

echo "Termine. Fichiers intermediaires dans : $OUT/"
xdg-open "$OUT/projections.png" 2>/dev/null || true