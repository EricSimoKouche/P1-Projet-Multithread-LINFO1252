#ifndef SEM_TAS_H
#define SEM_TAS_H 

#include <stdlib.h>
#include <stdint.h>
typedef struct sem_tas {
    uint32_t count;
} sem_tas_t;

static inline int sem_tas_init (sem_tas_t *sem, uint32_t value)
{
    sem->count = value;
    return 0;
}

static inline void sem_tas_wait(sem_tas_t *sem) 
{
    uint32_t expected, desired;
    __asm__ volatile (
        "1:\n\t"
        "movl %2, %0\n\t"
        "2:\n\t"
        "testl %0, %0\n\t"
        "jz 1b\n\t"
        "leal -1(%0), %1\n\t"
        "lock cmpxchgl %1, %2\n\t"
        "jnz 2b"
        : "=&a"(expected), "=&r"(desired), "+m"(sem->count)
        :
        : "cc", "memory", "ecx"
    );
}

static inline void sem_tas_post(sem_tas_t *sem) 
{
    __asm__ volatile (
        "lock addl $1, %0\n\t"
        : "+m"(sem->count)
        :
        : "cc", "memory", "ecx"
    ); 
}

static inline int sem_tas_destroy(sem_tas_t *sem){
    if (sem == NULL) 
        return -1;
    return 0;
}


#endif // SEM_TAS_H