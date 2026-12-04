#ifndef SEM_TATAS_H
#define SEM_TATAS_H 


#include <stdint.h>
#include "tatas.h"

typedef struct sem_tatas {
    volatile uint32_t count;
    mutex_tatas_t lock;
} sem_tatas_t;


static inline int sem_tatas_init (sem_tatas_t *sem, uint32_t value)
{
    sem->count = value;
    mutex_tatas_init(&(sem->lock));
    return 0;
}


static inline void sem_tatas_wait(sem_tatas_t *sem) 
{
    while(1){
        // on verrouille l'acces au compteur pour consulter la valeur du compteur en exclusion mutuelle
        mutex_tatas_lock(&(sem->lock));
        if(sem->count > 0){
            sem->count --;// on recupere l'acces
            mutex_tatas_unlock(&(sem->lock));// on libere le verrou interne
            break;
        }
        // on libere le verrou pour laisser les autres threads travailler
        mutex_tatas_unlock(&(sem->lock));
        // on fais une attente passive pour ne pas saturer le bus memoire
        while(sem->count ==0);
    }
}

static inline void sem_tatas_post(sem_tatas_t *sem) 
{
    mutex_tatas_lock(&(sem->lock));
    sem->count ++;
    mutex_tatas_unlock(&(sem->lock));

}

static inline int sem_tatas_destroy(sem_tatas_t *sem){
    if (sem == NULL) { 
        return -1; 
    } 
    return 0;
}

#endif
