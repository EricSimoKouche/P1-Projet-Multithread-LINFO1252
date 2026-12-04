#include "tatas.h"
#include "sem_tatas.h"
#include <pthread.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <error.h>
#include <errno.h>

typedef struct Data {
    int id;
    int PHILOSOPHES;
    mutex_tatas_t *baguettes;
} Data_t;

void mange(int id) 
{
    // printf("Philosophe [%d] mange\n", id);
}

void *philosophe(void *arg) 
{
    Data_t *data = (Data_t *) arg;
    int left = data->id; 
    int right = (left + 1) % data->PHILOSOPHES;
    int iter = 0;
    while (iter < 1000000)
    {
        // printf("Philosophe [%d] pense\n", data->id);
        if (left < right)
        {
            mutex_tatas_lock(&(data->baguettes[left]));
            mutex_tatas_lock(&(data->baguettes[right]));
        }
        else
        {
            mutex_tatas_lock(&(data->baguettes[right]));
            mutex_tatas_lock(&(data->baguettes[left]));
        }
        mange(data->id);

        mutex_tatas_unlock(&(data->baguettes[right]));
        mutex_tatas_unlock(&(data->baguettes[left]));

        iter++;
    }
    return (NULL);
}

int main(int argc, char *argv[]) 
{
    if (argc != 2)
    {
        error(EXIT_FAILURE, errno, "Incorrect number of parameter : %d", argc);
    }

    int PHILOSOPHES = atoi(argv[1]), err;
    if (PHILOSOPHES <= 1) 
        error(EXIT_FAILURE, errno, "The nombre de philosophes doit être d'au moins 2");
    
    pthread_t philosophes[PHILOSOPHES];
    mutex_tatas_t baguettes[PHILOSOPHES];
    Data_t *args;

    // 1. Initialiser les mutex_tatas_t
    for (int i = 0; i < PHILOSOPHES; i++) 
    {
        err = mutex_tatas_init(&(baguettes[i]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "mutex_tatas_init");
    }

    // 2. Reserver de l'espace mémoire pour les arguments de chaque threads
    args = (Data_t *) malloc(PHILOSOPHES * sizeof(Data_t));
    if (args == NULL) 
        error(EXIT_FAILURE, errno, "malloc");
    
    // 3.Initialiser les threads et lancer leurs executions par le mme occasion
    for (int i = 0; i < PHILOSOPHES; i++)
    {
        args[i].id = i;
        args[i].PHILOSOPHES = PHILOSOPHES;
        args[i].baguettes = baguettes;
        err = pthread_create(&(philosophes[i]), NULL, philosophe, (void *) &(args[i]));
        if (err != 0)
            error(EXIT_FAILURE, errno, "pthread_create");
    } 

    // 4. Attendre que chacun des threads ait fini de s'executer
    for (int i = PHILOSOPHES - 1; i >= 0; i--)
    {
        err = pthread_join(philosophes[i], NULL);
        if (err != 0)
            return -1;
    }

    // 5. Libérer les ressources mémoire alloués
    free(args);
    return (EXIT_SUCCESS);
}