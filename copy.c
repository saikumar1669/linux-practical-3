#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    char buf[1024];
    ssize_t n;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s source destination\n", argv[0]);
        exit(1);
    }
    int in = open(argv[1], O_RDONLY);
    if (in < 0) { perror("open source"); exit(1); }

    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0) { perror("open destination"); close(in); exit(1); }

    while ((n = read(in, buf, sizeof(buf))) > 0) {
        ssize_t done = 0;
        while (done < n) {
            ssize_t w = write(out, buf + done, n - done);
            if (w < 0) { perror("write"); exit(1); }
            done += w;
        }
    }
    if (n < 0) { perror("read"); exit(1); }
    if (close(in) < 0) { perror("close source"); exit(1); }
    if (close(out) < 0) { perror("close destination"); exit(1); }

    printf("File copied successfully\n");
    return 0;
}
