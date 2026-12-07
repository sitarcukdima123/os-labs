/* deadlock.c - two threads, two mutexes.
 * Default: both threads lock A then B (the fix, no deadlock).
 * -DSTUCK   : thread two locks B then A  -> deadlock
 * -DNOSLEEP : together with -DSTUCK, without sleep(1) -> deadlock only sometimes */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

#ifdef NOSLEEP
#define PAUSE()
#else
#define PAUSE() sleep(1)
#endif

void *one(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&A);
    printf("one: took A\n"); fflush(stdout);
    PAUSE();
    pthread_mutex_lock(&B);
    printf("one: took B, working\n"); fflush(stdout);
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    return NULL;
}

void *two(void *arg)
{
    (void)arg;
#ifdef STUCK
    pthread_mutex_lock(&B);              /* opposite order: B, then A */
    printf("two: took B\n"); fflush(stdout);
    PAUSE();
    pthread_mutex_lock(&A);
    printf("two: took A, working\n"); fflush(stdout);
    pthread_mutex_unlock(&A);
    pthread_mutex_unlock(&B);
#else
    pthread_mutex_lock(&A);              /* same order as one(): A, then B */
    printf("two: took A\n"); fflush(stdout);
    PAUSE();
    pthread_mutex_lock(&B);
    printf("two: took B, working\n"); fflush(stdout);
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
#endif
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, one, NULL);
    pthread_create(&t2, NULL, two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("main: both threads finished\n");
    return 0;
}
