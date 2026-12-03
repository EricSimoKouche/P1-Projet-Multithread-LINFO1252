#!/bin/bash 

THREADS=(2 4 8 16 32)
RUNS=5
TMP=$(mktemp)
PRIMITIVE="POSIX"

# 1. Philosophes 
FILENAME="results/philosophes.csv"
echo "N_Threads,Time,Primitive" > "$FILENAME"

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./build/part1/philosophes $X  2>&1
        cat "$TMP" >> "$FILENAME" 
    done
done

# 2. Producer Consumer
FILENAME="results/producer_consumer.csv"
echo "N_Threads,Time,Primitive" > "$FILENAME"

for ((run=1; run<=RUNS; run++)); do 
    for X in "${THREADS[@]}"; do
        arg=$((X/2))
        /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./build/part1/producer_consumer $arg $arg  2>&1
        cat "$TMP" >> "$FILENAME" 
    done
done

# # 3. Reader  Writer
# FILENAME="results/reader_writer.csv"
# echo "N_Threads,Time,Primitive" > "$FILENAME"

# for ((run=1; run<=RUNS; run++)); do 
#     for X in "${THREADS[@]}"; do
#         arg=$((X/2))
#         /usr/bin/time -f "$X,%e,$PRIMITIVE" -o "$TMP" ./build/part1/reader_writer $arg $arg  2>&1
#         cat "$TMP" >> "$FILENAME" 
#     done
# done
