#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define TOTAL_NUMS 10000000
#define NUM_THREADS 4

static int numbers[TOTAL_NUMS];
static long long global_prime_count = 0;
static pthread_mutex_t prime_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    int start;
    int end;
} Range;

static int is_prime(int n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int d = 3; (long long)d * d <= n; d += 2) {
        if (n % d == 0) return 0;
    }
    return 1;
}

static void *count_primes_worker(void *arg) {
    Range *r = (Range *)arg;
    long long local_count = 0;

    for (int i = r->start; i < r->end; i++) {
        if (is_prime(numbers[i])) {
            local_count++;
        }
    }

    pthread_mutex_lock(&prime_mutex);
    global_prime_count += local_count;
    printf("Hilo %d [%d .. %d) encontro %lld primos | Acumulado global: %lld\n",
           r->id, r->start, r->end, local_count, global_prime_count);
    fflush(stdout);
    pthread_mutex_unlock(&prime_mutex);

    return NULL;
}

int main(void) {
    srand((unsigned int)time(NULL));
    printf("Generando %d numeros enteros aleatorios...\n", TOTAL_NUMS);
    fflush(stdout);

    for (int i = 0; i < TOTAL_NUMS; i++) {
        numbers[i] = (rand() % 1000000) + 1;
    }

    pthread_t threads[NUM_THREADS];
    Range ranges[NUM_THREADS];
    int chunk = TOTAL_NUMS / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++) {
        ranges[t].id = t + 1;
        ranges[t].start = t * chunk;
        ranges[t].end = (t == NUM_THREADS - 1) ? TOTAL_NUMS : (t + 1) * chunk;
        pthread_create(&threads[t], NULL, count_primes_worker, &ranges[t]);
    }

    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    pthread_mutex_destroy(&prime_mutex);
    printf("Total final de numeros primos encontrados en %d elementos: %lld\n",
           TOTAL_NUMS, global_prime_count);
    return 0;
}
