#ifndef SEM_INTERNAL_H
#define SEM_INTERNAL_H
#include <nanvix/pm.h>
#define MAX_SEM 32

/* Semaphore structure */

struct semaphore
{
    unsigned key;
    int value;
    struct process *queue;
};

/* Semaphore table */
extern struct semaphore sem_table[MAX_SEM];

#endif