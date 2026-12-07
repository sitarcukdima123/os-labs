/* fire.c - the threads of one process share the same memory.
 * THREADS threads (2 by default, -DTHREADS=4 for part 2) add 1 to the
 * same global counter N times each, WITHOUT a lock.
 * Build: gcc -Wall -Wextra -pthread -o fire fire.c */
#include <stdio.h>
#include <pthread.h>

#ifndef THREADS
#define THREADS 2
#endif
#define N 1000000

long counter = 0;                 /* ONE variable, seen by all threads */

void *work(void *arg)
{
    long id = (long)arg;
    printf("thread %ld sees counter = %ld at start\n", id, counter);
    for (int i = 0; i < N; i++)
        counter++;                /* not atomic: load, add, store */
    return NULL;
}

int main(void)
{
    pthread_t t[THREADS];
    for (long i = 0; i < THREADS; i++)
        pthread_create(&t[i], NULL, work, (void *)(i + 1));
    for (int i = 0; i < THREADS; i++)
        pthread_join(t[i], NULL);
    long expected = (long)THREADS * N;
    printf("expected %ld, got %ld, lost %ld\n", expected, counter, expected - counter);
    return 0;
}
