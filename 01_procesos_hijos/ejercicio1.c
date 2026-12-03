cat << 'EOF' > 01_procesos_hijos/ejercicio1.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    int exit_codes[3] = {11, 22, 33};

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            srand((unsigned int)(time(NULL) ^ (getpid() * 7919)));
            int delay = (rand() % 3) + 1;
            printf("Hijo %d -> PID: %d | PPID: %d | Durmiendo %ds | Codigo salida: %d\n",
                   i + 1, getpid(), getppid(), delay, exit_codes[i]);
            fflush(stdout);
            sleep((unsigned int)delay);
            _exit(exit_codes[i]);
        }
    }

    int status;
    pid_t finished_pid;
    int order = 1;
    while ((finished_pid = wait(&status)) > 0) {
        if (WIFEXITED(status)) {
            printf("Orden %d -> Finalizo PID %d con codigo de salida: %d\n",
                   order++, finished_pid, WEXITSTATUS(status));
        }
    }

    return 0;
}
EOF
