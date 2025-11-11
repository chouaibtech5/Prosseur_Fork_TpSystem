#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid1, pid2;
    int status;

    /*  premier fils */
    pid1 = fork();
    if (pid1 < 0) {
        printf("Erreur lors de la création du premier processus fils\n");
        return 1;
    } else if (pid1 == 0) {
        sleep(4);
        printf("Fils 1 (PID=%d) : Tâche terminée\n", (int)getpid());
        return 0;
    }

    /* second fils */
    pid2 = fork();
    if (pid2 < 0) {
        printf("Erreur lors de la création du deuxième processus fils\n");
        return 1;
    } else if (pid2 == 0) {
        sleep(2);
        printf("Fils 2 (PID=%d) : Tâche terminée\n", (int)getpid());
        return 0;
    }

    /* attente du premier fils */
    // waitpid(pid1, NULL, 0);
    int w1 = wait(NULL);
    printf("Processus parent (PID=%d) : Fils 1 (PID=%d) s'est terminée\n", (int)getpid(), (int)w1);

    /* attente du second fils */
    // waitpid(pid2, NULL, 0);
    int w2 = wait(NULL);
    printf("Processus parent (PID=%d) : Fils 2 (PID=%d) s'est terminée\n", (int)getpid(), (int)w2);

    return 0;
}
