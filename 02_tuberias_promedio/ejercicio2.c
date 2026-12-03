#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define SIZE 10

int main(void) {
    int p2c[2]; // Tuberia 1: Padre -> Hijo
    int c2p[2]; // Tuberia 2: Hijo -> Padre

    if (pipe(p2c) == -1 || pipe(c2p) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(p2c[1]);
        close(c2p[0]);

        int arr[SIZE];
        ssize_t n = read(p2c[0], arr, sizeof(arr));
        close(p2c[0]);

        if (n != (ssize_t)sizeof(arr)) {
            perror("read hijo");
            _exit(1);
        }

        long long sum = 0;
        printf("Hijo (PID %d) recibio los 10 numeros: ", getpid());
        for (int i = 0; i < SIZE; i++) {
            printf("%d ", arr[i]);
            sum += arr[i];
        }
        printf("\n");
        fflush(stdout);

        double avg = (double)sum / SIZE;

        if (write(c2p[1], &avg, sizeof(avg)) != (ssize_t)sizeof(avg)) {
            perror("write hijo");
            _exit(1);
        }
        close(c2p[1]);
        _exit(0);
    }

    close(p2c[0]);
    close(c2p[1]);

    int nums[SIZE] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    printf("Padre (PID %d) enviando arreglo de %d enteros al hijo...\n", getpid(), SIZE);
    fflush(stdout);

    if (write(p2c[1], nums, sizeof(nums)) != (ssize_t)sizeof(nums)) {
        perror("write padre");
        return 1;
    }
    close(p2c[1]);

    double promedio = 0.0;
    if (read(c2p[0], &promedio, sizeof(promedio)) != (ssize_t)sizeof(promedio)) {
        perror("read padre");
        return 1;
    }
    close(c2p[0]);

    wait(NULL);
    printf("Padre (PID %d) recibio el promedio calculado: %.2f\n", getpid(), promedio);
    return 0;
}
