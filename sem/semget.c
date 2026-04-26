#include <nanvix/const.h>
#include <nanvix/pm.h>
#include <sys/sem.h>
#include "../sem.h"


/*
 * sys_semget()
 * Creates or gets a semaphore associated with a key.
 */
PUBLIC int sys_semget(unsigned key)
{
    int i;

    /* Search for existing semaphore */
    for (i = 0; i < MAX_SEM; i++)
    {
        if (sem_table[i].key == key)
            return i;
    }

    /* Create new semaphore */
    for (i = 0; i < MAX_SEM; i++)
    {
        if (sem_table[i].key == 0)
        {
            sem_table[i].key = key;
            sem_table[i].value = 0;
            sem_table[i].queue = NULL;
            return i;
        }
    }

    /* No space for new semaphore */
    return -1;
}