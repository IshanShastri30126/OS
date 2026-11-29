#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
int data = 0;
int reader_count = 0;
sem_t count_lock, write_lock;
void *reader(void *arg)
{
int id = *(int *)arg;
sem_wait(&count_lock);
reader_count++;
if (reader_count == 1)

sem_wait(&write_lock);
sem_post(&count_lock);
printf("Reader %d reads: %d\n", id, data);
sem_wait(&count_lock);
reader_count--;
if (reader_count == 0)
sem_post(&write_lock);
sem_post(&count_lock);
return NULL;
}
void *writer(void *arg)
{
int id = *(int *)arg;
sem_wait(&write_lock);
data += 10;
printf("Writer %d writes: %d\n", id, data);
sem_post(&write_lock);
return NULL;
}
int main(void)
{
pthread_t readers[3], writers[2];
int reader_ids[] = {1, 2, 3};
int writer_ids[] = {1, 2};
sem_init(&count_lock, 0, 1);
sem_init(&write_lock, 0, 1);
for (int i = 0; i < 3; i++)
pthread_create(&readers[i], NULL, reader, &reader_ids[i]);
for (int i = 0; i < 2; i++)
pthread_create(&writers[i], NULL, writer, &writer_ids[i]);
for (int i = 0; i < 3; i++)

pthread_join(readers[i], NULL);
for (int i = 0; i < 2; i++)
pthread_join(writers[i], NULL);
printf("Final data: %d\n", data);
sem_destroy(&count_lock);
sem_destroy(&write_lock);
return 0;
}
