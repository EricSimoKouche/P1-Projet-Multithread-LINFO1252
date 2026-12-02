#include "tas/tas.h"
#include "tatas/tatas.h"
#include <pthread.h>
#include <stdio.h>
#include <error.h>
#include <errno.h>

#define NB_TOT_SC 32768

typedef struct Data {
    int type_verrou;
    int nb_iterations;
    mutex_tas_t *tas;
    mutex_tatas_t *tatas;
}

int main (int argc, char *argv[]) 
{
    if (argc < 2) 
        error(EXIT_FAILURE, errno, "Nombre incorrect de paramètres: %d", argc);

    int type_verrou = atoi(argv[2]);
    int nbthreads = atoi(argv[1]);
    pthread_t threads[nbthreads];
    if ()
}