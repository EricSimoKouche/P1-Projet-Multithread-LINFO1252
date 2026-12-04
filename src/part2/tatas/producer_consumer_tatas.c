#include "sem_tatas.h"
#include "tatas.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <error.h>
#include <errno.h>

#define TOTAL_TARGET 131072
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define BUFFER_SIZE 8
int buffer[BUFFER_SIZE], produced_elts = 0, consumed_elts = 0;

typedef struct Data {
    int id;
    mutex_tatas_t *mutex;
    sem_tatas_t *empty;
    sem_tatas_t *full;
} Data_t;

void insert_item(int id, int item) 
{
    for (int i = 0; i < BUFFER_SIZE; i++) 
    {
        if (buffer[i] == 0) 
        {
            buffer[i] = item + 1;
            // printf("Producer [%d] a ecrit [%d] à l'index [%d]\n", id, buffer[i], i);
            produced_elts++;
            return;
        }
    }
}

void *producer(void *arg) 
{
    Data_t *data = (Data_t *) arg;
    while (true) 
    {
        sem_tatas_wait(data->empty);
        mutex_tatas_lock(data->mutex);

        if (produced_elts >= TOTAL_TARGET)
        {
            // printf("Objectif du jour atteint (Producer)\n");
            mutex_tatas_unlock(data->mutex);
            sem_tatas_post(data->empty);
            break;
        }

        insert_item(data->id, data->id);

        mutex_tatas_unlock(data->mutex);
        sem_tatas_post(data->full);

        for (int i = 0; i < 1000000; i++)   
            continue;
    }
    return (NULL);
}

void remove_item(int id)
{
    for (int i = 0; i < BUFFER_SIZE; i++) 
    {
        if (buffer[i] != 0)
        {
            // printf("Consumer [%d] a consomé [%d] à l'index [%d]\n", id, buffer[i], i);
            buffer[i] = 0;
            consumed_elts++;
            return;
        }
    }
}

void *consumer(void *arg)
{
    Data_t *data = (Data_t *) arg;
    while (true)
    {
        sem_tatas_wait(data->full);
        mutex_tatas_lock(data->mutex);
        
        remove_item(data->id);
        if (consumed_elts >= TOTAL_TARGET)
        {
            // printf("Objectif du jour atteint (Consomer)\n");
            mutex_tatas_unlock(data->mutex);
            sem_tatas_post(data->full);
            break;
        }

        mutex_tatas_unlock(data->mutex);
        sem_tatas_post(data->empty);
        for (int i=0; i<1000000; i++)
            continue;
    }
    
    return (NULL);
}

int main(int argc, char *argv[])
{
    if (argc < 3)
        error(EXIT_FAILURE, errno, "Nombre incorrecte de paramètres");
    
    // 1. Initialisation du buffer
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        buffer[i] = 0;
    }

    mutex_tatas_t mutex;
    sem_tatas_t empty;
    sem_tatas_t full;
    int prod = atoi(argv[1]), cons = atoi(argv[2]), err;
    pthread_t producers[prod], consumers[cons];
    Data_t *args;

    // 2. Initialisation du mutex et des semaphores
    err = mutex_tatas_init(&mutex);
    if (err != 0)
        error(EXIT_FAILURE, errno, "mutex_tatas_init");

    err = sem_tatas_init(&empty, 0, BUFFER_SIZE);
    if (err != 0)
        error(EXIT_FAILURE, errno, "sem_tatas_init (empty)");

    err = sem_tatas_init(&full, 0, 0);
    if (err != 0)
        error(EXIT_FAILURE, errno, "sem_tatas_init (full)");

    // 3. Reserver de l'espace mémoire pour les arguments de chaque thread 
    args = malloc((prod + cons) * sizeof(Data_t));
    if (args == NULL) 
    {
        error(EXIT_FAILURE, errno, "malloc");
    }

    // 4. Initialisation et lancement des threads
    for (int i = 0; i < prod; i++)
    {
        args[i].id = i;
        args[i].mutex = &mutex;
        args[i].empty = &empty;
        args[i].full = &full;
        err = pthread_create(&(producers[i]), NULL, producer, (void *) &(args[i]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_create (producer)");
    }
    for (int i = 0; i < cons; i++)
    {
        args[i + prod].id = i;
        args[i + prod].mutex = &mutex;
        args[i + prod].empty = &empty;
        args[i + prod].full = &full;
        err = pthread_create(&(consumers[i]), NULL, consumer, (void *) &(args[i + prod]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_create (consumer)");
    }

    // 5. Attendre que chaque thread ait terminé
    for (int i = 0; i < prod; i++)
    {
        err = pthread_join(producers[i], NULL);
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_join (producer)");
    }
    for (int i = 0; i < cons; i++)
    {
        err = pthread_join(consumers[i], NULL);
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_join (consumer)");
    }

    // 6. Libération du mutex et des semaphore. 
    free(args);

    return (EXIT_SUCCESS);
}