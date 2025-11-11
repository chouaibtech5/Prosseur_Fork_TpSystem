#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
int main(){
    int p= fork();
    if (p== -1 ) {printf("Error");
    } else if (p==0) {
        printf("je suis le fils mon pid %d \n", getpid());
    } else {
        printf("je suis le père mon pid %d \n", getpid());
    }
    return 0;
}