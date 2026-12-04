#!/bin/bash 
THREADS=(2 4 8 16 32) 
RUNS=5 
TMP=$(mktemp) 
PRIMITIVE="POSIX" 

# Dossier de destination des résultats (racine du projet : P1/results/) 
RESULTS_DIR="results" 

# Fichier de destination des resultats 
philosophes="$RESULTS_DIR/philosophes.csv"
producer_consumer="$RESULTS_DIR/producer_consumer.csv"
reader_writer="$RESULTS_DIR/reader_writer.csv"

# Dossier des fichier obtenues après compilation 
BUILD_DIR="build/part1"

# Suppression automatique du fichier temporaire à la fin du script 
trap "rm -f $TMP" EXIT 

# 1\. Philosophes 
for X in "${THREADS[@]}"; do
    for ((run=1; run<=RUNS; run++)); do
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" "$BUILD_DIR/philosophes" $X > /dev/null 2>&1 
        cat "$TMP" >> "$philosophes" 
    done 
done 

# 2\. Producer Consumer 
for X in "${THREADS[@]}"; do
    for ((run=1; run<=RUNS; run++)); do 
        arg=$((X/2)) 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" "$BUILD_DIR/producer_consumer" $arg $arg > /dev/null 2>&1 
        cat "$TMP" >> "$producer_consumer" 
    done 
done 

# 3\. Reader Writer 
for X in "${THREADS[@]}"; do
    for ((run=1; run<=RUNS; run++)); do 
        arg=$((X/2)) 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" "$BUILD_DIR/reader_writer" $arg $arg > /dev/null 2>&1 
        cat "$TMP" >> "$reader_writer" 
    done 
done