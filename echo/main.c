#include<stdio.h>
#include<string.h>
#include<stdbool.h>

int main(int argc, char **argv) {
    if (argc >= 2) {
        bool n;
        n = strcmp(argv[1],"-n") == 0 ? 1 : 0;      
        for (int i = n + 1; i < argc; i++) {
            printf("%s", argv[i]);
            if (i < argc -1)
                printf(" ");
        }
        if (n)
            return 0;
    }
    printf("\n");
    return 0;
}
