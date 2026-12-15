#include<stdio.h>
#include<unistd.h>
#include<errno.h>

int transmit(FILE *f);

int main(int argc, char **argv) {

    int err = 0;

    if (argc > 1) {

        for (int i = 1; i < argc; i++) {
            FILE *f = fopen(argv[i], "r");
            if (f == NULL) {
                char error[128];
                sprintf(error, "cat: %s", argv[i]);
                perror(error);
                err = 1;
                continue;
            }

            if (transmit(f)) err = 1;

            fclose(f);
        }

    }

    else
        err = transmit(stdin);

    return err;
}

int transmit(FILE *f) {
    char buffer[1024];
    int d = fileno(f);
    ssize_t size;
    ssize_t usado;
    
    while (size = read(d, buffer, 1024), size != 0) {
       if (size == -1) {
           if (errno == EINTR) {
               size = read(d, buffer, 1024);
           }
           else {
               perror("erro na leitura do arquivo");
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
                   perror("erro na escrite do arquivo");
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
