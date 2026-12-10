#include<stdio.h>
#include<string.h>
#include<stdbool.h>

int main(int argc, char **argv) {
    if (argc >= 2) {
        bool n = 0;
        bool g = 0;
        int f = 1;
        while (f < argc && (strcmp(argv[f], "-n") == 0 || strcmp(argv[f], "-g") == 0)) {
            if (strcmp(argv[f],"-n") == 0) n = 1;      
            if (strcmp(argv[f],"-g") == 0) g = 1;      
            f++;
        }


        for (int i = f; i < argc; i++) {
            char *str = argv[i];
            if (g && (str[0] != '\0')) printf("%c-%c-", str[0], str[0]);
            printf("%s", str);
            if (i < argc -1)
                printf(" ");
        }

        if (n)
            return 0;
    }

    printf("\n");
    return 0;
}
