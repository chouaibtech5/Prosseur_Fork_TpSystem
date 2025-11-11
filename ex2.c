#include <stdio.h>
#include <unistd.h>
int main ()
{
int p;
p = fork();
if (p == -1) {
    printf("Error");
}
else if (p == 0){ p = fork(); }
else{ p = fork(); }
printf("pid = %d , p = %d \n", getpid() , p);
return 0 ; 
}