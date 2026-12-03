#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>

#define ARRAY_SIZE 10000000

static int data_arr[ARRAY_SIZE];
static int target_x = 0;

static void get_timestamp(char *buf, size_t len) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buf, len, "%Y-%m-%d %H:%M:%S", tm_info);
}

static void *print_date_thread(void *arg) {
    (void)arg;
    char ts[64];
    for (int i = 0; i < 11; i++) { // 11 * 2s = 22s (> 20s)
        get_timestamp(ts, sizeof(ts));
        printf("[Proceso 1 - Hilo Consola] %s\n", ts);
        fflush(stdout);
        sleep(2);
    }
    return NULL;
}

static void *write_date_thread(void *arg) {
    (void)arg;
    char ts[64];
    for (int i = 0; i < 8; i++) { // 8 * 3s = 24s (> 20s)
        FILE *fp = fopen("07_procesos_hilos_fecha_busqueda/registro_fecha.txt", "a");
        if (fp) {
            get_timestamp(ts, sizeof(ts));
            fprintf(fp, "%s\n", ts);
            fclose(fp);
        }
        sleep(3);
    }
    return NULL;
}

typedef struct {
    int id;
    int start;
    int end;
} SearchArgs;

static void *search_worker(void *arg) {
    SearchArgs *s = (SearchArgs *)arg;
    int count = 0;
    for (int i = s->start; i < s->end; i++) {
        if (data_arr[i] == target_x) {
            count++;
        }
    }
    printf("[Proceso 2 - Hilo %d] Busqueda en [%d .. %d) finalizada. Ocurrencias de %d: %d\n",
           s->id, s->start, s->end, target_x, count);
    fflush(stdout);
    return NULL;
}

int main(void) {
    printf("Ingrese un numero entero x a buscar (0-999): ");
    fflush(stdout);
    if (scanf("%d", &target_x) != 1) {
        return 1;
    }

    srand((unsigned int)time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data_arr[i] = rand() % 1000;
    }

    time_t start_time = time(NULL);

    pid_t child1 = fork();
    if (child1 < 0) {
        perror("fork child1");
        return 1;
    }
    if (child1 == 0) {
        pthread_t t_console, t_file;
        pthread_create(&t_console, NULL, print_date_thread, NULL);
        pthread_create(&t_file, NULL, write_date_thread, NULL);
        pthread_join(t_console, NULL);
        pthread_join(t_file, NULL);
        _exit(0);
    }

    pid_t child2 = fork();
    if (child2 < 0) {
        perror("fork child2");
        return 1;
    }
    if (child2 == 0) {
        pthread_t s1, s2;
        SearchArgs a1 = {1, 0, ARRAY_SIZE / 2};
        SearchArgs a2 = {2, ARRAY_SIZE / 2, ARRAY_SIZE};
        pthread_create(&s1, NULL, search_worker, &a1);
        pthread_create(&s2, NULL, search_worker, &a2);
        pthread_join(s1, NULL);
        pthread_join(s2, NULL);
        _exit(0);
    }

    waitpid(child1, NULL, 0);
    waitpid(child2, NULL, 0);

    long elapsed = (long)(time(NULL) - start_time);
    printf("Ambos procesos hijos finalizaron en %ld segundos.\n", elapsed);
    return 0;
}
