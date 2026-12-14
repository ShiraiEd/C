#include<stdio.h>

int main(int argc, char **argv) {

    if ( argc == 1 ) {
       while (1) {
           char out[1024];
           scanf("%s", out);
           printf("%s\n", out);
       } 
    }

    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            printf("cat: %s: No such file or diretory\n", argv[i]); 
            continue;
        }

        char buffer[1024];
        while (fread(buffer, sizeof(char),sizeof(buffer)/sizeof(char), f)!= 0) {
            printf("%s", buffer);
        }

        fclose(f);
    }

    return 0;
}
