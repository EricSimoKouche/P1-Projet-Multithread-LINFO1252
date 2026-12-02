#ifndef SEM_TAS_H
#define SEM_TAS_H 

#include <stdlib.h>
#include <stdint.h>
typedef struct sem_tas {
    uint32_t count;
} sem_tas_t;

static inline int sem_tas_init (sem_tas_t *sem, int pshared, uint32_t value)
{
    sem->count = value;
    return 0;
}

static inline void sem_tas_wait(sem_tas_t *sem) 
{
    uint32_t tmp;
    __asm__ volatile (
        "1:\n\t"
        "movl %1, %0\n\t"
        "cmpl $0, %0\n\t"
        "je 1b\n\t"
        "sub $1, %0\n\t"
        "xchgl %0, %1"
        : "=&r"(tmp), "+m"(sem->count)
        :
        : "cc", "memory"
    );
}

static inline void sem_tas_post(sem_tas_t *sem) 
{
    uint32_t tmp;
    __asm__ volatile (
        "movl %1, %0\n\t"
        "addl $1, %0\n\t"
        "xchgl %0, %1"
        : "=&r"(tmp), "+m"(sem->count)
        :
        : "cc", "memory"
    ); 
}

#endif // SEM_TAS_H