#!/bin/bash 
THREADS=(2 4 8 16 32) 
RUNS=5 
TMP=$(mktemp) 
PRIMITIVE="TATAS" 

# Dossier de destination des résultats à la racine du projet (P1/results/) 
RESULTS_DIR="../../../results" 
mkdir -p "$RESULTS_DIR" 

# Suppression automatique du fichier temporaire à la fin du script 
trap "rm -f $TMP" EXIT 

# 1\. Philosophes TATAS 
FILENAME="$RESULTS_DIR/philosophes.csv" 
echo "N_Threads,Time,Primitive" >> "$FILENAME" 

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./philosophes_tatas $X > /dev/null 2>&1 
        cat "$TMP" >> "$FILENAME" 
    done
done 

# 2\. Producer Consumer TATAS 
FILENAME="$RESULTS_DIR/prod_cons.csv" 
echo "N_Threads,Time,Primitive" >> "$FILENAME" 

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do 
        arg=$((X/2)) 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./producer_consumer_tatas $arg $arg > /dev/null 2>&1 
        cat "$TMP" >> "$FILENAME"
    done 
done 

# 3\. Reader Writer TATAS 
FILENAME="$RESULTS_DIR/reader_writer.csv" 
echo "N_Threads,Time,Primitive" >> "$FILENAME" 

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do 
        arg=$((X/2)) 
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./reader_writer_tatas $arg $arg > /dev/null 2>&1 
        cat "$TMP" >> "$FILENAME" 
    done 
done