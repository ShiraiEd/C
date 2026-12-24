#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<errno.h>
#include<fcntl.h>

int transmit(int f, char *nome);

int main(int argc, char **argv) {

    int err = 0;

    if (argc > 1) {

        for (int i = 1; i < argc; i++) {
            int f = open(argv[i], O_RDONLY);
            if (f == -1) {
                fprintf(stderr, "cat: %s: %s\n", argv[i], strerror(errno));
                err = 1;
                continue;
            }

            if (transmit(f, argv[i])) err = 1;

            close(f);
        }

    }

    else
        err = transmit(0, "stdin");

    return err;
}

int transmit(int fd, char *nome) {
    char buffer[1024];
    ssize_t size;
    ssize_t usado;
    
    while (size = read(fd, buffer, 1024), size != 0) {
       if (size == -1) {
           if (errno == EINTR) {
               continue;
           }
           else {
               fprintf(stderr, "cat: %s: %s\n", nome, strerror(errno));
               return 1;
                  }

       }
 
       usado = 0;
       size_t sobra;
       while (sobra = size - usado, sobra) {
           ssize_t n = write(1, buffer + usado, sobra);
           if (n == -1) {
               if (errno == EINTR) {
                    continue;
               }
               else {
                   fprintf(stderr, "cat: %s: %s\n", nome, strerror(errno));
                   return 1;
               }
           }
           else {
               usado += n;
           }

       }
       
    }
    return 0;
}
