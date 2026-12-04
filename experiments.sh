#!/bin/bash
philosophes="results/philosophes.csv"
producer_consumer="results/producer_consumer.csv"
reader_writer="results/reader_writer.csv"
compare_lock="results/compare_lock.csv"

# 1. Compilation des applications
make 

# 2. Creation du fichier results
make results

# 3. Création et Remplissage des êntetes de chacun des fichiers csv 
for f in "$philosophes" "$producer_consumer" "$reader_writer" "$compare_lock" ; do 
    echo "N_Threads,Time,Primitive" > "$f"
done

# 4. Lancement des tests
make test 

# 5. Affichage du contenu des fichiers csv 
for f in "$philosophes" "$producer_consumer" "$reader_writer" "$compare_lock" ; do 
    echo "=== results/$f.csv ==="
    cat "$f"
done

# 6. Nettoyage
make clean