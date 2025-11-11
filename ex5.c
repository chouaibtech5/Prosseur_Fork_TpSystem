

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int exercice5_1(void) {
    pid_t pid;

    printf("\n=== EXERCICE 5.1: wait() ===\n");

    pid = fork();

    if (pid == -1) {
        perror("Erreur fork");
        return EXIT_FAILURE;
    }
    else if (pid == 0) {
        printf("Fils: Mon PID est %d\n", (int)getpid());
        printf("Fils: J'attends 3 secondes...\n");
        sleep(3);
        printf("Fils: J'ai fini d'attendre!\n");
        return EXIT_SUCCESS;
    }
    else {
        int status;
        pid_t retour;

        printf("Père: J'attends mon fils (PID=%d)\n", (int)pid);
        retour = waitpid(pid, &status, 0);

        if (retour == -1) {
            perror("Erreur waitpid");
            return EXIT_FAILURE;
        }

        if (WIFEXITED(status)) {
            printf("Père: Mon fils (PID=%d) a terminé avec code %d\n", (int)retour, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Père: Mon fils (PID=%d) a été tué par le signal %d\n", (int)retour, WTERMSIG(status));
        } else {
            printf("Père: Mon fils (PID=%d) a terminé de façon inattendue (status=0x%x)\n", (int)retour, status);
        }
    }

    return EXIT_SUCCESS;
}

int main(void) {
    return exercice5_1();
}
