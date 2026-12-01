#ifndef SEM_TAS_H
#define SEM_TAS_H 

#include <stdlib.h>

typedef struct sem_tas {
    uint count;
} sem_tas_t;

static inline void init (sem_tas_t *sem, int pshared, uint value)
{
    sem->count = value;
}

static inline void sem_wait(sem_tas_t *sem) 
{
    int tmp;
    __asm__ (
        
    );
}

static inline void sem_post(sem_tas_t *sem) 
{
    __asm__ (
        
    ); 
}