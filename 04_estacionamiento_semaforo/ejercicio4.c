#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_SPOTS 3
#define NUM_CARS 8

static sem_t parking_spots;

static void *car_thread(void *arg) {
    int car_id = *(int *)arg;

    sem_wait(&parking_spots);
    printf("Auto %d estacionado\n", car_id);
    fflush(stdout);

    sleep(2);

    printf("Auto %d saliendo\n", car_id);
    fflush(stdout);
    sem_post(&parking_spots);

    return NULL;
}

int main(void) {
    pthread_t cars[NUM_CARS];
    int ids[NUM_CARS];

    sem_init(&parking_spots, 0, NUM_SPOTS);

    for (int i = 0; i < NUM_CARS; i++) {
        ids[i] = i + 1;
        pthread_create(&cars[i], NULL, car_thread, &ids[i]);
    }

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    sem_destroy(&parking_spots);
    return 0;
}
