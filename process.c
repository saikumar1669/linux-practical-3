#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child: PID = %d, Parent PID = %d\n", getpid(), getppid());
        printf("Child: running ls -l using exec\n");
        fflush(stdout);
        execlp("ls", "ls", "-l", NULL);
        perror("exec failed");
        exit(1);
    } else {
        int status;
        if (wait(&status) < 0) {
            perror("wait failed");
            exit(1);
        }
        printf("Parent: PID = %d, Child PID = %d\n", getpid(), pid);
        printf("Parent: child finished with status %d\n", WEXITSTATUS(status));
    }
    return 0;
}
