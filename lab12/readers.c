/* readers.c - readers and writers: many readers together, a writer alone.
 * room  = 1 when nobody is inside (a writer or the group of readers holds it)
 * rlock = protects the counter "readers" */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t room, rlock;
int readers = 0;
int data = 0;

void *reader(void *arg)
{
    long id = (long)arg;
    sem_wait(&rlock);
    if (++readers == 1)            /* the first reader locks the room */
        sem_wait(&room);
    sem_post(&rlock);

    printf("reader %ld reads %d   (readers inside: %d)\n", id, data, readers);
    fflush(stdout);
    usleep(200000);

    sem_wait(&rlock);
    if (--readers == 0)            /* the last reader opens the room */
        sem_post(&room);
    sem_post(&rlock);
    return NULL;
}

void *writer(void *arg)
{
    long id = (long)arg;
    sem_wait(&room);               /* alone in the room */
    data++;
    printf("writer %ld writes %d  (readers inside: %d)\n", id, data, readers);
    fflush(stdout);
    usleep(200000);
    sem_post(&room);
    return NULL;
}

int main(void)
{
    pthread_t t[5];
    sem_init(&room, 0, 1);
    sem_init(&rlock, 0, 1);
    pthread_create(&t[0], NULL, reader, (void *)1);
    pthread_create(&t[1], NULL, reader, (void *)2);
    pthread_create(&t[2], NULL, writer, (void *)1);
    pthread_create(&t[3], NULL, reader, (void *)3);
    pthread_create(&t[4], NULL, writer, (void *)2);
    for (int i = 0; i < 5; i++)
        pthread_join(t[i], NULL);
    return 0;
}
