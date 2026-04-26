#include <stdio.h>
#include <sys/sem.h>
#include <unistd.h>

#define EMPTY 1
#define FULL 2
#define MUTEX 3

int main(void)
{
    int empty, full, mutex;

    empty = semget(EMPTY);
    full  = semget(FULL);
    mutex = semget(MUTEX);

    semctl(empty, SETVAL, 5);
    semctl(full, SETVAL, 0);
    semctl(mutex, SETVAL, 1);

    if (fork() == 0)
    {
        /* Consumer */
        while (1)
        {
            semop(full, -1);
            semop(mutex, -1);

            printf("Consumer consumed item\n");

            semop(mutex, 1);
            semop(empty, 1);

            sleep(1);
        }
    }
    else
    {
        /* Producer */
        while (1)
        {
            semop(empty, -1);
            semop(mutex, -1);

            printf("Producer produced item\n");

            semop(mutex, 1);
            semop(full, 1);

            sleep(1);
        }
    }

    return 0;
}