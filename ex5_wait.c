
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid, retour;
    int status;

    printf("\n=== EXERCICE 5.1: wait() ===\n");

    pid = fork();

    if (pid == -1) {
        perror("Erreur fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        printf("Fils: Mon PID est %d\n", (int)getpid());
        printf("Fils: J'attends 10 secondes...\n");
        sleep(10);
        printf("Fils: J'ai fini d'attendre!\n");
        return 0;
    } else {
    
        printf("Père: J'attends mon fils (PID=%d)\n", (int)pid);
        // retour = wait(&status);
        retour = wait(NULL);
        if (retour == -1) {
            perror("Erreur wait");
            exit(EXIT_FAILURE);
        } else {
            printf("Père: Mon fils (PID=%d) a terminé\n", (int)retour);
        }
    }

    return 0;
}
