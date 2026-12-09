#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct Node {
    char *s;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct List {
    Node *head;
    Node *tail;
    int len;
} List;

List *new_list(void);
Node *new_node(char *string);
void append_node(List *l, Node *n);
Node *find_node(List *l, char *s); 
void delete_node(List *l, char *s);
void delete_list(List *l); 

int main(void) {
    List *l = new_list();
    int choice;
    char input[256];

    while(1) {
        printf("\n1. append\n2. find\n3. delete\n4. print list\n5. quit\n>> ");
        scanf("%d", &choice);
        printf("\n");
        getchar();

        switch (choice) {
        case 1:
            printf("add string: \n");
            fgets(input, sizeof input, stdin);
            input[strcspn(input, "\n")] = '\0';
            Node *n = new_node(input);
            if (n) append_node(l, n);
            printf("List items: %d\n", l->len);
            break;
        case 2:
            printf("find string :\n");
            fgets(input, sizeof input, stdin);
            input[strcspn(input, "\n")] = '\0';
            Node *found = find_node(l, input);
            if (found) printf("string encontrada na lista\n");
            else printf("string nao esta na lista\n");
            break;
        case 3:
            printf("string a se deletar: \n");
            fgets(input, sizeof input, stdin);
            input[strcspn(input, "\n")] = '\0';
            delete_node(l, input);
            printf("deletado\n");
            break;
        case 4:
            for (Node *n=l->head; n; n = n->next)
                printf("%s\n", n->s);
            break;
        case 5:
            delete_list(l);
            printf("lista deletada, saindo...\n");
            return 0;
        default:
            printf("opcao invalida\n");
        }
    }
}

List *new_list(void) {
    List *l = malloc(sizeof(*l));
    if (!l) return NULL;
    l->len = 0;
    l->head=l->tail=NULL;
    return l;
}

Node *new_node(char *string) {
    Node *n = malloc(sizeof(*n));
    if (!n) return NULL;
    n->s = strdup(string);
    if (!n->s) {
        free(n);
        return NULL;
    }
    n->prev=n->next=NULL;
    return n;
}

void append_node(List *l, Node *n) {
    if (l->head == NULL) {
        l->head=l->tail = n;
        l->len = 1;
        return;
    }
    n->prev=l->tail;
    n->next = NULL;
    l->tail->next=n;
    l->tail=n;
    l->len++;
    return;
}

Node *find_node(List *l, char *s) {
    Node *p = l->head;
    while(p != NULL){
        if (strcmp(p->s, s) == 0) return p;
        p = p->next;
    }
    return NULL;
}

void delete_node(List *l, char *s) {
    Node *n = find_node(l, s);
    if (!n) return;
    if (n->next) 
        n->next->prev=n->prev;
    else
        l->tail=n->prev;
    if (n->prev)
        n->prev->next = n-> next;
    else
        l->head=n->next;

    free(n->s);
    free(n);
    l->len--;
}

void delete_list(List *l) {
    Node *current = l->head;
    while (current) {
        Node *next = current->next;
        free(current->s);
        free(current);
        current = next;
    }
    free(l);
}
