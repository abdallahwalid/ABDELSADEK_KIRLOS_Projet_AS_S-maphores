#include <nanvix/const.h>
#include <sys/sem.h>
#include "../sem.h"


/*
 * sys_semctl()
 * Control operations on semaphores.
 */
PUBLIC int sys_semctl(int semid, int cmd, int val)
{
    if (semid < 0 || semid >= MAX_SEM)
        return -1;

    switch (cmd)
    {
        case GETVAL:
            return sem_table[semid].value;

        case SETVAL:
            sem_table[semid].value = val;
            return 0;

        case IPC_RMID:
            sem_table[semid].key = 0;
            sem_table[semid].value = 0;
            return 0;

        default:
            return -1;
    }
}