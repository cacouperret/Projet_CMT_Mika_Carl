#!/bin/bash
# Pipeline : code_SSP.m -> main.c -> s_omega_to_G.c -> projections_advenced.m
# Usage : chmod +x script.sh && ./script.sh

set -e                      # stoppe le script a la premiere erreur
set -o pipefail

# ---------- configuration ----------
# (un alias ne marche pas dans un script, on utilise une variable)
MATLAB=/usr/local/bin/matlab-2021b

# se placer dans le dossier du script (ou se trouvent les .m, .c et .csv)
cd "$(dirname "$0")"

# dossier de sortie pour les fichiers intermediaires
OUT=out
mkdir -p "$OUT"

# ---------- verification des fichiers ----------
FICHIERS=(
    SSP1-1.9_2015-2100.csv
    SSP2-4.5_2015-2100.csv
    SSP3-7.0_2015-2100.csv
    SSP4-3.4_2015-2100.csv
    SSP5-8.5_2015-2100.csv
    code_SSP.m
    main.c
    s_omega_to_G.c
    projections_advenced.m
)
for f in "${FICHIERS[@]}"; do
    if [ ! -f "$f" ]; then
        echo "ERREUR : fichier introuvable : $f" >&2
        exit 1
    fi
done

# ---------- compilation ----------
echo "[0/4] Compilation des programmes C..."
gcc -Wall -O2 -o main main.c -lm
gcc -Wall -O2 -o s_omega_to_G s_omega_to_G.c -lm

# ---------- etape 1 : MATLAB code_SSP ----------
echo "[1/4] MATLAB : code_SSP (5 datasets SSP)..."
"$MATLAB" -batch "addpath(genpath('.')); code_SSP" > "$OUT/res_code_SSP.txt"

# ---------- etape 2 : main.c ----------
echo "[2/4] C : main..."
./main < "$OUT/res_code_SSP.txt" > "$OUT/res_main.txt"

# ---------- etape 3 : s_omega_to_G.c ----------
echo "[3/4] C : s_omega_to_G..."
./s_omega_to_G < "$OUT/res_main.txt" > "$OUT/res_s_omega_to_G.txt"

# ---------- etape 4 : MATLAB projections_advenced ----------
echo "[4/4] MATLAB : projections_advenced..."
"$MATLAB" -batch "addpath(genpath('.')); projections_advenced('$OUT/res_s_omega_to_G.txt')"

echo "Termine. Fichiers intermediaires dans : $OUT/"