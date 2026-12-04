THREADS=(2 4 8 16 32)
RUNS=5
TMP=$(mktemp)
PRIMITIVE="TAS"

# Dossier de destination des résultats (racine du projet : P1/results/) 
RESULTS_DIR="../../../results" 
mkdir -p "$RESULTS_DIR" 

# Suppression automatique du fichier temporaire à la fin du script 
trap "rm -f $TMP" EXIT 

# 1\. Philosophes 
FILENAME="$RESULTS_DIR/philosophes.csv" 
echo "N_Threads,Time,Primitive" >> "$FILENAME"


for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./philosophes_tas $X > /dev/null 2>&1
        cat "$TMP" >> "$FILENAME" 
    done
done

# 2. Producer Consumer
FILENAME="$RESULTS_DIR/prod_cons.csv"
echo "N_Threads,Time,Primitive" >> "$FILENAME"

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do
        arg=$((X/2))
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./producer_consumer_tas $arg $arg > /dev/null 2>&1
        cat "$TMP" >> "$FILENAME" 
    done
done

#3. Reader  Writer
FILENAME="$RESULTS_DIR/reader_writer.csv" 
echo "N\_Threads,Time,Primitive" >> "$FILENAME"

for ((run=1; run<=RUNS; run++)); do 
   for X in "${THREADS[@]}"; do
        arg=$((X/2))
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./reader_writer_tas $arg $arg > /dev/null 2>&1
        cat "$TMP" >> "$FILENAME" 
    done
done