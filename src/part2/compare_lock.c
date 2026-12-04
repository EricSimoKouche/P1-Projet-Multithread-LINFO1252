#include "tas/tas.h"
#include "tatas/tatas.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <error.h>
#include <errno.h>

#define NB_TOT_SC 32768

typedef struct Data {
    int type_verrou;
    int sc_per_thread;
    mutex_tas_t *tas;
    mutex_tatas_t *tatas;
} Data_t;

void *func(void *arg) 
{
    Data_t *data = (Data_t *) arg;
    for (int i = 0; i < data->sc_per_thread; i++) 
    {
        if (data->type_verrou == 0) // tas 
        {
            mutex_tas_lock(data->tas);
        } 
        else // tatas 
        {
            mutex_tatas_lock(data->tatas);
        } 

        // Section critique
        for (int i=0; i<10000; i++);

        if (data->type_verrou == 0) // tas 
        {
            mutex_tas_unlock(data->tas);
        } 
        else // tatas
        {
            mutex_tatas_unlock(data->tatas);
        }
    }

    return (NULL);
}

int main (int argc, char *argv[]) 
{
    if (argc < 3) 
        error(EXIT_FAILURE, errno, "Nombre incorrect de paramètres: %d", argc);

    int nb_thread = atoi(argv[1]), type_verrou = atoi(argv[2]), err;
    pthread_t threads[nb_thread];
    mutex_tas_t tas;
    mutex_tatas_t tatas;
    Data_t *args;

    // 1. Initialisatiton du mutex 
    if (type_verrou == 0)
        mutex_tas_init(&tas);
    else 
        mutex_tatas_init(&tatas);

    // 2. Allocation de ressources pour le stockage des arguments des threads 
    args = (Data_t *) malloc(nb_thread * sizeof(Data_t));
    if (args == NULL) 
        error(EXIT_FAILURE, errno, "malloc");

    // 3. Initialisation et lancement des threads 
    int sc_per_thread = NB_TOT_SC / nb_thread;
    for (int i = 0; i < nb_thread; i++) 
    {
        args[i].type_verrou = type_verrou;
        args[i].sc_per_thread = sc_per_thread;
        args[i].tas = &tas;
        args[i].tatas = &tatas;
        err = pthread_create(&(threads[i]), NULL, func, (void *) &(args[i]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_create");
    }

    // 4. Attendre la fin de chaque thread 
    for (int i = 0; i < nb_thread; i++) 
    {
        err = pthread_join(threads[i], NULL);
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_join");
    }

    // 5. libérer les ressources allouées 
    free(args);

    return (EXIT_SUCCESS);

}
