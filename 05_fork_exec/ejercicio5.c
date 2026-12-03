#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t p1 = fork();
    if (p1 < 0) {
        perror("fork 1");
        return 1;
    }
    if (p1 == 0) {
        printf("proceso 1\n");
        fflush(stdout);
        _exit(0);
    }
    waitpid(p1, NULL, 0);

    pid_t p2 = fork();
    if (p2 < 0) {
        perror("fork 2");
        return 1;
    }
    if (p2 == 0) {
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("execlp ls");
        _exit(1);
    }
    waitpid(p2, NULL, 0);

    pid_t p3 = fork();
    if (p3 < 0) {
        perror("fork 3");
        return 1;
    }
    if (p3 == 0) {
        execlp("touch", "touch", "texto.txt", (char *)NULL);
        perror("execlp touch");
        _exit(1);
    }
    waitpid(p3, NULL, 0);

    pid_t p4 = fork();
    if (p4 < 0) {
        perror("fork 4");
        return 1;
    }
    if (p4 == 0) {
        execlp("sh", "sh", "-c", "cat *.c", (char *)NULL);
        perror("execlp cat");
        _exit(1);
    }
    waitpid(p4, NULL, 0);

    return 0;
}
