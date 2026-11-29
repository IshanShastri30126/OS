#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#define SIZE 5
#define ITEMS 10
int buffer[SIZE];
int in = 0, out = 0;
sem_t empty, full, lock;
void *producer(void *arg)
{
(void)arg;
for (int item = 1; item <= ITEMS; item++) {
sem_wait(&empty);
sem_wait(&lock);
buffer[in] = item;
printf("Produced: %d\n", item);
  
in = (in + 1)%SIZE;
sem_post(&lock);
sem_post(&full);
}
return NULL;
}
void *consumer(void *arg)
{
(void)arg;
for (int i = 0; i < ITEMS; i++) {
sem_wait(&full);
sem_wait(&lock);
int item = buffer[out];
printf("Consumed: %d\n", item);
out = (out +1)%SIZE;
sem_post(&lock);
sem_post(&empty);
}
return NULL;
}
int main(void)
{
pthread_t p, c;
sem_init(&empty, 0, SIZE);
sem_init(&full, 0, 0);
sem_init(&lock, 0, 1);
pthread_create(&p, NULL, producer, NULL);
pthread_create(&c, NULL, consumer, NULL);
pthread_join(p, NULL);
pthread_join(c, NULL);
sem_destroy(&empty);
sem_destroy(&full);
sem_destroy(&lock);
return 0;
}}
