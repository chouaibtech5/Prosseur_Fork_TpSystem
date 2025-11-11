#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s [execv|execlp|execvp|execle]\n", prog);
}

int main(int argc, char **argv) {
    pid_t pid, w;
    int status;
    const char *mode = "execv"; /* default */
     if (argc > 1) mode = argv[1];

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /* Child */
        printf("Child: je suis le fils, PID=%d, PPID=%d\n", (int)getpid(), (int)getppid());

        if (strcmp(mode, "execv") == 0) {
            char *const args[] = {"ls", "-la", "/", NULL};
            
            execv("/bin/ls", args);
           
            perror("execv");
            _exit(EXIT_FAILURE);
        }

        else if (strcmp(mode, "execlp") == 0) {
           
            execlp("ls", "ls", "-la", "/", (char *)NULL);
            perror("execlp");
            _exit(EXIT_FAILURE);
        }

        else if (strcmp(mode, "execvp") == 0) {
            char *const args[] = {"ls", "-la", "/", NULL};
            execvp("ls", args);
            perror("execvp");
            _exit(EXIT_FAILURE);
        }

        else if (strcmp(mode, "execle") == 0) {
                    const char *envp[] = {"HOME=/root_from_execle", "PATH=/usr/bin:/bin", NULL};
            execle("/usr/bin/env", "env", (char *)NULL, (char *const *)envp);
            perror("execle");
            _exit(EXIT_FAILURE);
        }

        else {
            fprintf(stderr, "Unknown mode: %s\n", mode);
            usage(argv[0]);
            _exit(EXIT_FAILURE);
        }

        _exit(EXIT_SUCCESS);
    }

    printf("Parent: je suis le pere, PID=%d, enfant PID=%d\n", (int)getpid(), (int)pid);

    w = waitpid(pid, &status, 0);
    if (w == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    if (WIFEXITED(status)) {
        printf("Parent: Child (PID=%d) exited with code %d\n", (int)w, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Parent: Child (PID=%d) killed by signal %d\n", (int)w, WTERMSIG(status));
    } else {
        printf("Parent: Child (PID=%d) ended with status 0x%x\n", (int)w, status);
    }

    return EXIT_SUCCESS;
}
