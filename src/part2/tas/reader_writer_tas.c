#include "sem_tas.h"
#include "tas.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <error.h>
#include <semaphore.h>

#define NBRE_ECRITURE 6400
#define NBRE_LECTURE  25400

// Structure d'argument de chaque thread
typedef struct {
    int id;
    int count; // Nombre d'opérations attribué a un thread
} Data_threads;

// Variables globales de synchronisation
mutex_tas_t mutex_readcount;
mutex_tas_t mutex_writecount;
mutex_tas_t z; // Garantit qu'un seul lecteur attend sur rsem

sem_tas_t wsem; // Accès à la base de données 
sem_tas_t rsem; 

int readcount = 0;
int writecount = 0;


void handle_error(int err, const char *msg) {
    if (err != 0) {
        errno = err;
        perror(msg);
        exit(EXIT_FAILURE);
    }
}

/* Routine du Thread Écrivain (Writer) */
void *writer(void *arg) {
    Data_threads *data = (Data_threads *)arg;

    for (int i = 0; i < data->count; i++) {
        // Signalement de l'arrivée d'un écrivain
        mutex_tas_lock(&mutex_writecount);
        writecount++;
        if (writecount == 1) {
            // Le premier écrivain ferme le portail des lecteurs
            sem_tas_wait(&rsem);
        }
        mutex_tas_unlock(&mutex_writecount);

        // Demande d'acces exclusif a la base de donnees
        sem_tas_wait(&wsem);

        //ZONE CRITIQUE 
        for (volatile int k = 0; k < 10000; k++);

        sem_tas_post(&wsem); // Libération de la base de données

        // Signalement du départ d'un écrivain
        mutex_tas_lock(&mutex_writecount);
        writecount--;
        if (writecount == 0) {
            // Le dernier écrivain rouvre le portail des lecteurs
            sem_tas_post(&rsem);
        }
        mutex_tas_unlock(&mutex_writecount);
    }

    return NULL;
}

/* Routine du Thread Lecteur (Reader) */
void *reader(void *arg) {
    Data_threads *data = (Data_threads *)arg;

    for (int i = 0; i < data->count; i++) {
        mutex_tas_lock(&z);
        sem_tas_wait(&rsem); // Attente si le portail est fermé par un écrivain

        mutex_tas_lock(&mutex_readcount);
        readcount++;
        if (readcount == 1) {
            // Le premier lecteur verrouille la base contre les écrivains
            sem_tas_wait(&wsem);
        }
        mutex_tas_unlock(&mutex_readcount);

        sem_tas_post(&rsem);
        mutex_tas_unlock(&z);

        // ZONE CRITIQUE 
        for (volatile int k = 0; k < 10000; k++);

        mutex_tas_lock(&mutex_readcount);
        readcount--;
        if (readcount == 0) {
            // Le dernier lecteur libère la base pour les écrivains
            sem_tas_post(&wsem);
        }
        mutex_tas_unlock(&mutex_readcount);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        error(EXIT_FAILURE, errno, "Incorrect number of parameter\n");
        
    }

    int read = atoi(argv[1]);
    int write = atoi(argv[2]);
    

    if (write <= 0 || read <= 0) {
        fprintf(stderr, "Le nombre de threads doit être > 0\n");
        return EXIT_FAILURE;
    }

    pthread_t reader_threads[read];
    pthread_t writer_threads[write];

    //  Initialisation 
    handle_error(mutex_tas_init(&mutex_readcount), "mutex_tas_init");
    handle_error(mutex_tas_init(&mutex_writecount), "mutex_tas_init");
    handle_error(mutex_tas_init(&z), "mutex_tas_init");

    handle_error(sem_tas_init(&wsem, 0, 1), "sem_tas_tas_init");
    handle_error(sem_tas_init(&rsem, 0, 1), "sem_tas_tas_init");

    // Allocation mémoire pour les arguments
    Data_threads *args = malloc((read + write) * sizeof(Data_threads));
    if (args == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

   
    int reads_par_thread = NBRE_LECTURE / read;
    int rem_reads = NBRE_LECTURE % read;

    for (int i = 0; i < read; i++) {
        args[i].id = i + 1;
        args[i].count = reads_par_thread + (i == 0 ? rem_reads : 0);
        int err = pthread_create(&reader_threads[i], NULL, reader, &args[i]);
        handle_error(err, "pthread_create (reader)");
    }

  
    int writes_par_thread = NBRE_ECRITURE / write;
    int rem_writes = NBRE_ECRITURE % write;

    for (int i = 0; i < write; i++) {
        int idx = read + i;
        args[idx].id = i + 1;
        args[idx].count = writes_par_thread + (i == 0 ? rem_writes : 0);
        int err = pthread_create(&writer_threads[i], NULL, writer, &args[idx]);
        handle_error(err, "pthread_create (writer)");
    }

   
    for (int i = 0; i < read; i++) {
        handle_error(pthread_join(reader_threads[i], NULL), "pthread_join (reader)");
    }
    for (int i = 0; i < write; i++) {
        handle_error(pthread_join(writer_threads[i], NULL), "pthread_join (writer)");
    }

    // 6. Nettoyage des ressources
    sem_tas_destroy(&rsem);
    sem_tas_destroy(&wsem);
    mutex_tas_destroy(&mutex_readcount);
    mutex_tas_destroy(&mutex_writecount);
    mutex_tas_destroy(&z);

    free(args);

    return EXIT_SUCCESS;
}