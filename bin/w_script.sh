set -e
set -o pipefail

MATLAB=/usr/local/bin/matlab-2021b

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
RESULTS="$ROOT/results"            # all intermediate files end up here
BIN="$ROOT/bin"
mkdir -p "$RESULTS"

# Checking files
for f in data/SSP1-1.9_2015-2100.csv data/SSP2-4.5_2015-2100.csv \
         data/SSP3-7.0_2015-2100.csv data/SSP4-3.4_2015-2100.csv \
         data/SSP5-8.5_2015-2100.csv data/dataset.csv \
         read_data/w_dataset_to_ab.m read_data/sort_SSP.m \
         read_data/projections.m src/main.c \
         src/w_omega_to_G.c src/pCO2_to_omega.c src/pCO2_to_omega.h; do
    [ -f "$ROOT/$f" ] || { echo "ERROR : file missing : $f" >&2; exit 1; }
done

# Compilation
echo "[0/5] Compilation of C programs"
gcc -Wall -O2 -o "$BIN/main" "$ROOT/src/main.c" "$ROOT/src/pCO2_to_omega.c" -lm
gcc -Wall -O2 -o "$BIN/w_omega_to_G" "$ROOT/src/w_omega_to_G.c"

# Read and write .csv files in current folder -> work in $RESULTS
cp "$ROOT"/data/SSP*.csv "$ROOT"/data/dataset.csv "$RESULTS"/
cd "$RESULTS"

echo "[1/5] MATLAB : sort_SSP -> pCO2s.csv"
"$MATLAB" -batch "addpath('$ROOT/read_data'); sort_SSP"

echo "[2/5] C : main (pCO2s.csv -> omegas.csv)"
$BIN/main

echo "[3/5] MATLAB : w_dataset_to_ab (dataset.csv -> w_ab.csv)"
"$MATLAB" -batch "addpath('$ROOT/read_data'); w_dataset_to_ab"

rm -f "$RESULTS"/SSP*.csv "$RESULTS"/dataset.csv # removal of data files in "results"

echo "[4/5] C : w_omega_to_G (omegas.csv + w_ab.csv -> Gs.csv)"
$BIN/w_omega_to_G

echo "[5/5] MATLAB : projections (Gs.csv -> projections.png)"
"$MATLAB" -batch "addpath('$ROOT/read_data'); projections"

echo "Done. Intermediate files in : $RESULTS/"
xdg-open "$RESULTS/projections.png" 2>/dev/null || true