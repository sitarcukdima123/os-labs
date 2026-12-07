/* race.c - two threads add 1 to the same counter N times each, no protection.
 * Build: gcc -Wall -pthread -o race race.c   (no -O2: keep counter++ in memory)
 * Variants (same file, -D option):
 *   -DUSE_MUTEX     counter++ inside pthread_mutex_lock/unlock
 *   -DUSE_SEM=k     counter++ inside sem_wait/sem_post, semaphore starts at k
 *   -DUSE_ATOMIC    atomic_fetch_add, no lock at all (optional task)
 */
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>

#define N 1000000

#ifdef USE_ATOMIC
atomic_long counter = 0;
#else
long counter = 0;                         /* shared by both threads */
#endif
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
sem_t s;

void *add(void *arg)
{
    (void)arg;
    for (int i = 0; i < N; i++) {
#if defined(USE_MUTEX)
        pthread_mutex_lock(&m);           /* critical section starts */
        counter++;
        pthread_mutex_unlock(&m);         /* critical section ends */
#elif defined(USE_SEM)
        sem_wait(&s);                     /* 1 -> 0: I am inside */
        counter++;
        sem_post(&s);                     /* 0 -> 1: the next may enter */
#elif defined(USE_ATOMIC)
        atomic_fetch_add(&counter, 1);    /* load+add+store as one step */
#else
        counter++;                        /* load, add, store: NOT atomic */
#endif
    }
    return NULL;
}

int main(void)
{
#ifdef USE_SEM
    sem_init(&s, 0, USE_SEM);
#endif
    pthread_t a, b;
    pthread_create(&a, NULL, add, NULL);
    pthread_create(&b, NULL, add, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("counter = %ld (expected %d)\n", (long)counter, 2 * N);
    return 0;
}
