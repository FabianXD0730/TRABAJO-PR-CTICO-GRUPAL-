#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define BUFFER_SIZE 5
#define ITEMS_PER_PRODUCER 10

static int buffer[BUFFER_SIZE];
static int in_idx = 0;
static int out_idx = 0;

static sem_t sem_empty; // Inicia en 5 (espacios disponibles)
static sem_t sem_full;  // Inicia en 0 (elementos listos para consumir)
static pthread_mutex_t buf_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *producer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
        int item = rand() % 100;

        sem_wait(&sem_empty);
        pthread_mutex_lock(&buf_mutex);

        buffer[in_idx] = item;
        printf("[Productor %d] Inserto %2d en posicion %d\n", id, item, in_idx);
        fflush(stdout);
        in_idx = (in_idx + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buf_mutex);
        sem_post(&sem_full);

        usleep(120000);
    }
    return NULL;
}

static void *consumer(void *arg) {
    int id = *(int *)arg;
    int total_items = (2 * ITEMS_PER_PRODUCER) / 2;

    for (int i = 0; i < total_items; i++) {
        sem_wait(&sem_full);
        pthread_mutex_lock(&buf_mutex);

        int item = buffer[out_idx];
        printf("  [Consumidor %d] Extrajo %2d desde posicion %d\n", id, item, out_idx);
        fflush(stdout);
        out_idx = (out_idx + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buf_mutex);
        sem_post(&sem_empty);

        usleep(180000);
    }
    return NULL;
}

int main(void) {
    srand((unsigned int)time(NULL));
    sem_init(&sem_empty, 0, BUFFER_SIZE);
    sem_init(&sem_full, 0, 0);

    pthread_t p1, p2, c1, c2;
    int p_ids[2] = {1, 2};
    int c_ids[2] = {1, 2};

    pthread_create(&p1, NULL, producer, &p_ids[0]);
    pthread_create(&p2, NULL, producer, &p_ids[1]);
    pthread_create(&c1, NULL, consumer, &c_ids[0]);
    pthread_create(&c2, NULL, consumer, &c_ids[1]);

    pthread_join(p1, NULL);
    pthread_join(p2, NULL);
    pthread_join(c1, NULL);
    pthread_join(c2, NULL);

    sem_destroy(&sem_empty);
    sem_destroy(&sem_full);
    pthread_mutex_destroy(&buf_mutex);
    printf("Buffer circular finalizado: 20 elementos producidos y consumidos correctamente.\n");
    return 0;
}
