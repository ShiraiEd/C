#include<stdio.h>
#include<dirent.h>
#include<string.h>
#include<errno.h>
#include<stdlib.h>

void pfe(DIR *dp);
int compare(const void *a, const void *b);

typedef struct {
    char **entry;
    size_t n;
    size_t cap;
}EntryVec;

EntryVec newvec(void) {
    EntryVec v = {NULL, 0, 0};
    return v;
}

int addentry(EntryVec *v, char *en) {
    if (v->cap == v->n) {
        if(v->cap==0) {
            char **temp = malloc(32 * sizeof(char *));
            if (temp==NULL) {
                return 1;
            }
            v->entry = temp;
            v->cap = 32;
        }
        else {
            size_t newcap = v->cap * 2;
            char **temp = realloc(v->entry, newcap * sizeof(char *));
            if (temp == NULL) {
                return 1;
            }
            v->entry = temp;
            v->cap = newcap;
        }
    }
    v->entry[v->n] = en;
    v->n++;
    return 0;
}



int main(int argc, char **argv) {
    int err = 0;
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
                if (errno == ENOTDIR) {
                    fprintf(stdout, "%s\n", argv[i]);
                    continue;
                }
                else {
                    fprintf(stderr, "ls: %s: %s\n", argv[i], strerror(errno));
                    err = 1;
                    continue;
                }
            }
            if (argc > 2) {
            printf("%s:\n", argv[i]);
            }
            pfe(dp);
            closedir(dp);
            if (i != (argc - 1)) printf("\n");
        }
    }

    return err;
}


void pfe(DIR *dp) {
    struct dirent *d;
    int count = 0;
    while ((d = readdir(dp)) != NULL) {
        if (d->d_name[0] == '.') continue;
        printf("%-*s", 16 , d->d_name);
        if (++count % 5 == 0) printf("\n");
    }
    if (count % 5 != 0) {
    printf("\n");
    }
}

int compare(const void *a, const void *b) {
    const char *x = *(const char * const *)a;
    const char *y = *(const char * const *)b;
    return strcmp(x, y);
}
