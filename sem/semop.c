#include <nanvix/const.h>
#include <nanvix/pm.h>
#include <sys/sem.h>
#include "../sem.h"

/*
 * sys_semop()
 * Performs operations on a semaphore.
 */
PUBLIC int sys_semop(int semid, int op)
{
    if (semid < 0 || semid >= MAX_SEM)
        return -1;

    /* DOWN operation */
    if (op < 0)
    {
        while (sem_table[semid].value == 0)
        {
            sleep(&sem_table[semid].queue, PROC_SLEEPING);
        }

        sem_table[semid].value--;
    }

    /* UP operation */
    if (op > 0)
    {
        sem_table[semid].value++;
        wakeup(&sem_table[semid].queue);
    }

    return 0;
}