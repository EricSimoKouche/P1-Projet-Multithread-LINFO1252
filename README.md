# P1 – Projet Multithread (LINFO1252)

## Auteur(s)
Nom, matricule
Eric Jucaël Simo Kouche     - 04322400
Ange Stessy Ndjatcha Nya    - 11872400

## Description
Étude de la synchronisation entre threads en C :
- Partie 1 : philosophes, producteurs-consommateurs, lecteurs-écrivains
  avec les primitives POSIX.
- Partie 2 : mêmes problèmes avec des verrous maison (TAS, TATAS) en
  assembleur x86 et une sémaphore `sem_tas`, puis comparaison des performances.

## Structure
- `src/part1/` : implémentations avec primitives standard + `benchmark_part1.sh`
- `src/part2/tas/`, `src/part2/tatas/` : verrous et sémaphores maison ainsi des scripts `benchmark_tas.sh` `benchmark_tatas.sh`
- `src/part2/compare_lock.c` : comparaison TAS vs TATAS, plus un script `benchmark_compare_lock.sh`
- `graphes/generate_plot.py` : génrère le graphes de performances
- `Rapport.pdf` : rapport

## Compilation
    make all      # compile tout dans build/
    make clean    # supprime build/ et results/

## Exécution
    ./build/part1/philosophes <nb_threads>
    ./build/part1/producer_consumer <nb_threads> <nb_threads>
    ./build/part1/reader_writer <nb_threads> <nb_threads>
    ./build/part2/tas/philosophes_tas <nb_threads>
    ./build/part2/tas/producer_consumer_tas <nb_threads> <nb_threads>
    ./build/part2/tas/reader_writer_tas <nb_threads> <nb_threads>
    ./build/part2/tatas/philosophes_tatas <nb_threads>
    ./build/part2/tatas/producer_consumer_tatas <nb_threads> <nb_threads>
    ./build/part2/tatas/reader_writer_tatas <nb_threads> <nb_threads>
    ./build/part2/compare_lock <nb_threads> <0=TAS | 1=TATAS>


## Benchmarks
    make test     # crée le dossier results/ et génère les CSV dans results/

## Generation des graphes
    make graph    # lance le script python qui construis les graphes

## Prérequis
gcc, make, Linux x86-64 (assembleur inline), pthread.
