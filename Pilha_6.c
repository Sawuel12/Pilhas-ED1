//Usando os conceitos de TAD, implemente uma pilha sobre uma lista.

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void iniciar(Pilha* p) {
    p->topo = NULL;
}

int pVazia(Pilha* p) {
    return (p->topo == NULL);
}

void empilhar(Pilha* p, int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->dado = valor;
    novo->prox = p->topo;
    p->topo = novo;
}

int desempilhar(Pilha* p, int* valor) {
    if (pVazia(p)) return 0;

    No* temp = p->topo;
    *valor = temp->dado;
    p->topo = temp->prox;
    free(temp);
    return 1;
}

void imprimir(Pilha* p) {
    No* atual = p->topo;
    printf("Pilha: ");
    while (atual != NULL) {
        printf("%d ", atual->dado);
        atual = atual->prox;
    }
    printf("\n");
}

void liberar(Pilha* p) {
    int temp;
    while (desempilhar(p, &temp));
}

int main() {
    Pilha p;
    int valor;
    iniciar(&p);

    empilhar(&p, 10);
    empilhar(&p, 20);
    empilhar(&p, 30);

    imprimir(&p);

    if (desempilhar(&p, &valor))
        printf("Elemento desempilhado: %d\n", valor); 

    imprimir(&p); 

    liberar(&p); 
    return 0;
}
