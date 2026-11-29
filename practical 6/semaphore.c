#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#define TIMES 100000
int counter = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
sem_t semaphore;
void *mutex_worker(void *arg)
{
(void)arg;
for (int i = 0; i < TIMES; i++) {
pthread_mutex_lock(&mutex);
counter++;
pthread_mutex_unlock(&mutex);
}
return NULL;
}
void *semaphore_worker(void *arg)
{
(void)arg;
for (int i = 0; i < TIMES; i++) {
sem_wait(&semaphore);
counter++;
sem_post(&semaphore);
}
return NULL;
}
int main(void)
{
pthread_t t1, t2;
pthread_create(&t1, NULL, mutex_worker, NULL);
pthread_create(&t2, NULL, mutex_worker, NULL);
pthread_join(t1, NULL);
pthread_join(t2, NULL);
printf("Using mutex: counter = %d\n", counter);
counter = 0;
sem_init(&semaphore, 0, 1);

pthread_create(&t1, NULL, semaphore_worker, NULL);
pthread_create(&t2, NULL, semaphore_worker, NULL);
pthread_join(t1, NULL);
pthread_join(t2, NULL);
printf("Using semaphore: counter = %d\n", counter);
pthread_mutex_destroy(&mutex);
sem_destroy(&semaphore);
return 0;
}
