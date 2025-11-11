#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    int i, j;
    pid_t p;

    for (i = 0; i < 4; i++) {
        switch (p = fork()) {
            case -1:
                perror("fork error");
                break;

            case 0:
                // Code exécuté par le fils
                printf("Je suis le fils %d (PID=%d)\n", i+1, getpid());
                for (j = 1; j <= 3; j++) {
                    printf("Fils %d -> %d\n", i+1, j);
                    sleep(1);
                }
                return 0; 

            default:
                break;
        }
    }

    sleep(2);
    printf("Le père (PID=%d) a terminé.\n", getpid());
    return 0;
}
