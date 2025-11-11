#include <stdio.h>
#include <unistd.h>

int main() {
    
        int  p = fork();
        if (fork()&&(!fork())) { if (fork()||fork()) { fork();}}
        if (p == 0) {
            printf(" %d\n", getpid());
            return 0;
        }
    

}
