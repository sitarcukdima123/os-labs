/* parking.c - a semaphore as a counter: CARS cars, PLACES places.
 * Build with -DPLACES=1 to turn it into a lock. */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#ifndef PLACES
#define PLACES 3
#endif
#define CARS 6

sem_t places;                        /* number of free places */
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
int inside = 0;                      /* only for printing */

void *car(void *arg)
{
    long id = (long)arg;
    sem_wait(&places);               /* take a place, or wait for one */
    pthread_mutex_lock(&m);
    inside++;
    printf("car %ld parks    (inside: %d)\n", id, inside);
    pthread_mutex_unlock(&m);

    usleep(200000);                  /* stays 0.2 s */

    pthread_mutex_lock(&m);
    inside--;
    printf("car %ld leaves   (inside: %d)\n", id, inside);
    pthread_mutex_unlock(&m);
    sem_post(&places);               /* give the place back */
    return NULL;
}

int main(void)
{
    pthread_t t[CARS];
    sem_init(&places, 0, PLACES);
    for (long i = 0; i < CARS; i++)
        pthread_create(&t[i], NULL, car, (void *)(i + 1));
    for (int i = 0; i < CARS; i++)
        pthread_join(t[i], NULL);
    return 0;
}
