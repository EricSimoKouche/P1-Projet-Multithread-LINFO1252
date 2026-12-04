#ifndef TAS_H
#define TAS_H

#include <stdlib.h>
#include <stdint.h>

typedef struct mutex_tas {
    volatile int lock;
} mutex_tas_t;

static inline int mutex_tas_init(mutex_tas_t *mutex)
{
    mutex->lock = 0;
    return 0;
}


static inline void mutex_tas_lock(mutex_tas_t *mutex)
{
    int tmp;
    __asm__ volatile (
        "1:\n\t"
        "movl $1, %0\n\t"
        "xchgl %0, %1\n\t"
        "testl %0, %0\n\t"
        "jnz 1b"
        : "=&r"(tmp), "+m"(mutex->lock)
        :
        : "cc", "memory"
    );
}

static inline void mutex_tas_unlock(mutex_tas_t *mutex)
{
    int tmp = 0;
    __asm__ volatile (
        "xchgl %0, %1"
        : "+r"(tmp), "+m"(mutex->lock)
        :
        : "cc", "memory"
    );
}

static inline int mutex_tas_destroy(mutex_tas_t *mutex) { 
    if (mutex == NULL) { 
        return -1; 
    } 
    mutex->lock = 0; // Réinitialise l'état du verrou à libre 
    return 0; 
}
#endif // TAS_H