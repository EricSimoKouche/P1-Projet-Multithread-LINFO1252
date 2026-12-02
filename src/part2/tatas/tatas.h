#ifndef TATAS_H
#define TATAS_H

#include <stdlib.h>

typedef struct mutex_tatas {
    int lock;
} mutex_tatas_t;

static inline int mutex_tatas_init(mutex_tatas_t *mutex)
{
    mutex->lock = 0;
    return 0;
}

static inline void mutex_tatas_lock(mutex_tatas_t *mutex) 
{

} 

static inline void mutex_tatas_unlock(mutex_tatas_t *mutex) 
{
    
}

#endif // TATAS_H