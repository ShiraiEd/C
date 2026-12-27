#include<stdio.h>
#include<dirent.h>
#include<string.h>
#include<errno.h>
#include<stdlib.h>

void pfe(DIR *dp);
int compare(const void *a, const void *b);

int main(int argc, char **argv) {
    qsort(argv + 1, argc - 1, sizeof(char *), compare);
    if (argc == 1) {
        DIR *dp = opendir(".");
        if (dp == NULL) {
            fprintf(stderr, "ls: %s: %s\n", ".", strerror(errno));
            return 1;
        }
        pfe(dp);
        closedir(dp);
    }
    else {
        for(int i = 1; i < argc; i++) {
            DIR *dp = opendir(argv[i]);
            if (dp == NULL) {
                fprintf(stderr, "ls: %s: %s\n", argv[i], strerror(errno));
                return 1;
            }
            printf("%s:\n", argv[i]);
            pfe(dp);
            closedir(dp);
            if (i != (argc - 1)) printf("\n");
        }
    }

    return 0;
}

void pfe(DIR *dp) {
    struct dirent *d;
    int count = 0;
    while ((d = readdir(dp)) != NULL) {
        if (d->d_name[0] == '.') continue;
        printf("%-*s", 16 , d->d_name);
        if (++count % 5 == 0) printf("\n");
    }
    printf("\n");
}

int compare(const void *a, const void *b) {
    const char *x = *(const char * const *)a;
    const char *y = *(const char * const *)b;
    return strcmp(x, y);
}
