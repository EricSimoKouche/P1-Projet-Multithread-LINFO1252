#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct Data {
    int id;
    int PHILOSOPHES;
    pthread_mutex_t *baguettes;
} Data_t;

void mange(int id)
{
    // printf("Philosophe [%d] mange\n", id);
}

void *philosophe(void *arg)
{
    Data_t* data = (Data_t *) arg;
    int left = data->id;
    int right = (left + 1) % data->PHILOSOPHES;
    int iter = 0;
    while (iter < 1000000)
    {
        // printf("Philosophe [%d] pense\n", data->id);
        if (left < right)
        {
            pthread_mutex_lock(&(data->baguettes[left]));
            pthread_mutex_lock(&(data->baguettes[right]));
        }
        else
        {
            pthread_mutex_lock(&(data->baguettes[right]));
            pthread_mutex_lock(&(data->baguettes[left]));
        }
        mange(data->id);

        pthread_mutex_unlock(&(data->baguettes[right]));
        pthread_mutex_unlock(&(data->baguettes[left]));

        iter++;
    }
    return (NULL);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Incorrect number of parameter: %d\n", argc);
        return -1;
    }
    

    int PHILOSOPHES = atoi(argv[1]), err;
    if (PHILOSOPHES <= 1) {
        printf("The number of philosophes has to be at least 3\n");
        return -1;
    }
    pthread_t philosophes[PHILOSOPHES];
    pthread_mutex_t baguettes[PHILOSOPHES];
    Data_t *args;

    // 1.Initialiser les mutex
    for (int i = 0; i < PHILOSOPHES; i++) 
    {
        err = pthread_mutex_init(&(baguettes[i]), NULL);
        if (err != 0)
            return -1;
    }

    // 2. Reserver de l'espace memoire pour les arguments de chaque threads
    args = (Data_t *) malloc(PHILOSOPHES * sizeof(Data_t));
    if (args == NULL)   
        return -1;

    // 3.Initialiser les threads et lancer leurs executions par le mme occasion
    for (int i = 0; i < PHILOSOPHES; i++)
    {
        args[i].id = i;
        args[i].PHILOSOPHES = PHILOSOPHES;
        args[i].baguettes = baguettes;
        err = pthread_create(&(philosophes[i]), NULL, philosophe, (void *) &(args[i]));
        if (err != 0)
            return -1;
    }

    // 4. Attendre que chacun des threads ait fini de s'executer
    for (int i = PHILOSOPHES - 1; i >= 0; i--)
    {
        err = pthread_join(philosophes[i], NULL);
        if (err != 0)
            return -1;
    }

    // 5. destruire les mutex utilisé
    for (int i = 0; i < PHILOSOPHES; i++) {
        err = pthread_mutex_destroy(&(baguettes[i]));
        if (err != 0)
            return -1;
    }

    // 6. Libérer les données allouées en mémoire.  
    free(args);

    return (EXIT_SUCCESS);
}