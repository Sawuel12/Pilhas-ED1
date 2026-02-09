//Implemente a funcionalidade de uma fila a partir de um TAD pilha (sugestão: use 2 pilhas).

#include <stdio.h>

#define MAX 100

typedef struct {
    int dados[MAX];
    int topo;
} Pilha;

void iniciar(Pilha *p) {
    p->topo = -1;
}

int pVazia(Pilha *p) {
    return p->topo == -1;
}

int empilhar(Pilha *p, int valor) {
    if (p->topo == MAX - 1) return 0;
    p->dados[++p->topo] = valor;
    return 1;
}

int desempilhar(Pilha *p, int *valor) {
    if (pVazia(p)) return 0;
    *valor = p->dados[p->topo--];
    return 1;
}

typedef struct {
    Pilha entrada;
    Pilha saida;
} Fila;

void iniciarFila(Fila *f) {
    iniciar(&f->entrada);
    iniciar(&f->saida);
}

void enfileirar(Fila *f, int valor) {
    empilhar(&f->entrada, valor);
}

int desenfileirar(Fila *f, int *valor) {
    int temp;

    if (pVazia(&f->saida)) {
        while (!pVazia(&f->entrada)) {
            desempilhar(&f->entrada, &temp);
            empilhar(&f->saida, temp);
        }
    }

    return desempilhar(&f->saida, valor);
}

void imprimirFila(Fila *f) {
    Pilha tempEntrada = f->entrada;
    Pilha tempSaida = f->saida;
    Pilha aux;
    int valor;

    iniciar(&aux);

    while (!pVazia(&tempSaida)) {
        desempilhar(&tempSaida, &valor);
        printf("%d ", valor);
    }

    while (!pVazia(&tempEntrada)) {
        desempilhar(&tempEntrada, &valor);
        empilhar(&aux, valor);
    }

    while (!pVazia(&aux)) {
        desempilhar(&aux, &valor);
        printf("%d ", valor);
    }

    printf("\n");
}

int main() {
    Fila fila;
    int valor;

    iniciarFila(&fila);

    enfileirar(&fila, 10);
    enfileirar(&fila, 20);
    enfileirar(&fila, 30);

    printf("Fila atual: ");
    imprimirFila(&fila);

    desenfileirar(&fila, &valor);
    printf("Removido: %d\n", valor);

    enfileirar(&fila, 40);

    printf("Fila atual: ");
    imprimirFila(&fila);

    desenfileirar(&fila, &valor);
    printf("Removido: %d\n", valor);

    printf("Fila atual: ");
    imprimirFila(&fila);

    return 0;
}