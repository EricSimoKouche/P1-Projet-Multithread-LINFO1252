#include <pthread.h>
#include <stdio.h>
#include <stdio.h>
#include <errno.h>
#include <error.h>
#include "sem_tas.h"
#include "tas.h"

#define NB_TOT_SC 32 

typedef struct Data 
{
    int id;
    int NTHREADS;
    sem_tas_t *sem;
    mutex_tas_t *mutex;
} Data_t;

void *func(void *arg) 
{
    Data_t *data = (Data_t *) arg;
    sem_tas_wait(data->sem);
    mutex_tas_lock(data->mutex);
    printf("Thread [%d]\n", data->id);
    mutex_tas_unlock(data->mutex);
    sem_tas_post(data->sem);
    return (NULL);
}

int main(int argc, char *argv[]) 
{
    if (argc <= 1) 
        error(EXIT_FAILURE, errno, "Incorrect number of parameter.");

    int NTHREADS = atoi(argv[1]), err;
    pthread_t threads[NTHREADS];
    sem_tas_t sem;
    mutex_tas_t mutex;
    Data_t *args; 

    // 1. Allouer de l'espace pour les arguements des threads 
    args = (Data_t *) malloc(NTHREADS * sizeof(Data_t));
    if (args == NULL) 
        error(EXIT_FAILURE, errno, "malloc");

    // 2. Initialisation du mutex et du semaphore
    sem_tas_init(&sem, 0, 2);
    mutex_tas_init(&mutex);

    // 3. Initialisation et lancement des threads 
    for (int i = 0; i < NTHREADS; i++) 
    {
        args[i].id = i; 
        args[i].NTHREADS = NTHREADS;
        args[i].sem = &sem;
        args[i].mutex = &mutex;
        err = pthread_create(&(threads[i]), NULL, func, (void *) &(args[i]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_create");
    }

    // 4. Attendre la fin de chaque thread 
    for (int i = 0; i < NTHREADS; i++) 
    {
        err = pthread_join(threads[i], NULL);
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_join");
    }

    free(args);
    return (EXIT_SUCCESS);

}