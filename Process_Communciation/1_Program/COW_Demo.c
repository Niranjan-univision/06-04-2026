#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define SIZE (50 * 1024 * 1024)   // 50 MB

void print_stat(const char *tag) {
    char path[64], buf[1024];
    sprintf(path, "/proc/%d/stat", getpid());

    FILE *fp = fopen(path, "r");
    if (!fp) return;

    long minflt, majflt;
    fgets(buf, sizeof(buf), fp);
    fclose(fp);

    sscanf(buf,
           "%*d %*s %*c %*d %*d %*d %*d %*d "
           "%*u %ld %*u %ld",
           &minflt, &majflt);

    printf("[%s] PID=%d Minor=%ld Major=%ld\n",
           tag, getpid(), minflt, majflt);
}

int main() {
    char *ptr = malloc(SIZE);

    print_stat("After malloc (no access)");

    // Touch memory (causes MINOR faults)
    for (int i = 0; i < SIZE; i += 4096)
        ptr[i] = 1;

    print_stat("After first touch");

    pid_t pid = fork();

    if (pid == 0) {
        // CHILD PROCESS
        print_stat("Child before write (COW not triggered)");

        // Write again → triggers COW → MINOR faults
        for (int i = 0; i < SIZE; i += 4096)
            ptr[i] = 2;

        print_stat("Child after write (COW happened)");
        exit(0);
    } else {
        wait(NULL);

        print_stat("Parent after child exit");
    }

    free(ptr);
    return 0;
}
