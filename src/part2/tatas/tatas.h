#ifndef TATAS_H
#define TATAS_H

#include <stdlib.h>
#include <stdint.h>

typedef struct mutex_tatas {
    volatile uint32_t lock;
} mutex_tatas_t;

static inline int mutex_tatas_init(mutex_tatas_t *mutex)
{
    mutex->lock = 0;
    return 0;
}

// Fonction auxiliaire : exécute xchg et se rassure que l'echange se fait bien en memoire
static inline uint32_t xchg_materiel(volatile uint32_t *addr, uint32_t new_valeur) { 
    uint32_t old_valeur; 
    __asm__ volatile ( 
        "xchgl %0, %1" 
        : "=r"(old_valeur), "+m"(*addr) 
        : "0"(new_valeur) 
        : "memory" 
    ); 
    return old_valeur; 
}
static inline void mutex_tatas_lock(mutex_tatas_t *mutex) 
{
    //prélecture dans le cache local
    while(1){
        // Attente passive dans le cache local
        while(mutex->lock == 1){}// boucle  sans emetre de requete dans le bus memoire
        if(xchg_materiel(&(mutex->lock),1) == 0){
            //le verrou est libre
            break;
        }

    }

} 

static inline void mutex_tatas_unlock(mutex_tatas_t *mutex) 
{
    mutex->lock = 0;
}

static inline int mutex_tatas_destroy(mutex_tatas_t *mutex) 
{ 
    if (mutex == NULL) { 
        return -1; 
    } 
    mutex->lock = 0; // Remet l'état du verrou à libre (0) 
    return 0; 
}
#endif // TATAS_H
