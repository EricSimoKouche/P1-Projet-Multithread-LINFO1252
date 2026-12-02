#include "sem_tas.h"
#include "tas.h"
#include <stdio.h>
#include <pthread.h>
#include <error.h>
#include <errno.h>

#define NTHREADS 2
sem_tas_t rendezvous;
mutex_tas_t mutex;
int count = 0;

void first_phase(void) 
{
    printf("First phase\n");
}

void second_phase(void) 
{
    printf("Second phase\n");
}

void *func(void *arg) 
{
    for (int i = 0; i < 4; i++) 
    {
        first_phase();

        mutex_tas_lock(&mutex);
        count++;
        if (count == NTHREADS) 
            sem_tas_post(&rendezvous);

        mutex_tas_unlock(&mutex);
        
        sem_tas_wait(&rendezvous);
        sem_tas_post(&rendezvous);

        second_phase();
    }
    
    return (NULL);
}

int main(int argc, char *argv[])
{
    pthread_t thread[NTHREADS];
    int err;

    // 1. Initialisation du semaphore et du mutex
    sem_tas_init(&rendezvous, 0, 0);
    mutex_tas_init(&mutex);

    // 2. Initialisation et lancement des threads
    for (int i = 0; i < NTHREADS; i++)
    {
        err = pthread_create(&(thread[i]), NULL, func, NULL);
        if (err != 0)
        {
            error(err, errno, "pthread_create");
        }
    }

    // 3. Attente de la fin d'execution de chacun des threads
    for (int i = 0; i < NTHREADS; i++)
    {
        err = pthread_join(thread[i], NULL);
        if (err != 0)
        {
            error(err, errno, "pthread_join");
        }
    }
    return (EXIT_SUCCESS);
}
