#!/bin/bash
THREADS=(1 2 4 8 16 32)
RUNS=5
TMP=$(mktemp)

# Fichier de destination des résultats (racine du projet : P1/results/) 
compare_lock="results/compare_lock.csv"

# Dossier des fichier obtenues après compilation 
BUILD_DIR="build/part2"

# Suppression automatique du fichier temporaire à la fin du script 
trap "rm -f $TMP" EXIT 

# 1. Primitive TAS 
PRIMITIVE="TAS"
for X in "${THREADS[@]}"; do
    for ((run=1; run<=RUNS; run++)); do 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" "$BUILD_DIR/compare_lock" $X 0 > /dev/null 2>&1 
        cat "$TMP" >> "$compare_lock"
    done
done 



# 2. Primite TATAS
PRIMITIVE="TATAS"
for X in "${THREADS[@]}"; do 
    for ((run=1; run<=RUNS; run++)); do 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" "$BUILD_DIR/compare_lock" $X 1 > /dev/null 2>&1 
        cat "$TMP" >> "$compare_lock" 
    done
done 
