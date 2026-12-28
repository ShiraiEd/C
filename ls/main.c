#include<stdio.h>
#include<dirent.h>
#include<string.h>
#include<errno.h>
#include<stdlib.h>

int pfe(DIR *dp);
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

void freevec(EntryVec *v) {
    for (size_t i = 0; i < v->n; i++){
        free(v->entry[i]);
    }
    free(v->entry);
}

int addentry(EntryVec *v, const char *en) {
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
    char *temp = strdup(en);
    if (temp == NULL) {
        return 1;
    }
    v->entry[v->n] = temp;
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
        if(pfe(dp)) err = 1;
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
            if(pfe(dp)) err = 1;
            closedir(dp);
            if (i != (argc - 1)) printf("\n");
        }
    }

    return err;
}


int pfe(DIR *dp) {
    struct dirent *d;
    EntryVec v = newvec();
    while ((d = readdir(dp)) != NULL) {
        if (d->d_name[0] == '.') continue;
        if (addentry(&v, d->d_name)) {
            freevec(&v);
            return 1;
        }
    }
    qsort(v.entry, v.n, sizeof(char *), compare);
    for (size_t count = 0; count <  v.n; count++) {
        printf("%-*s", 16 , v.entry[count]);
        if ((count + 1) % 5 == 0) printf("\n");
    }
    
    if (v.n % 5 != 0) printf("\n");
    freevec(&v);

    return 0;
}

int compare(const void *a, const void *b) {
    const char *x = *(const char * const *)a;
    const char *y = *(const char * const *)b;
    return strcmp(x, y);
}
