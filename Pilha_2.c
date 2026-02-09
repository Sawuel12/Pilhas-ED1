//Desenvolva uma rotina para inverter a posição dos elementos de uma pilha P.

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

int pCheia(Pilha *p) {
    return p->topo == MAX - 1;
}

int push(Pilha *p, int elemento) {
    if (pCheia(p)) return 0;
    p->dados[++p->topo] = elemento;
    return 1;
}

int pop(Pilha *p, int *removido) {
    if (pVazia(p)) return 0;
    *removido = p->dados[p->topo--];
    return 1;
}

void exibir(Pilha *p) {
    for (int i = 0; i <= p->topo; i++) {
        printf("%d ", p->dados[i]);
    }
    printf("\n");
}

void inverterP(Pilha *p) {
    Pilha aux;
    iniciar(&aux);
    int temp;

    while (!pVazia(p)) {
        pop(p, &temp);
        push(&aux, temp);
    }

    while (!pVazia(&aux)) {
        pop(&aux, &temp);
        push(p, temp);
    }
}

int main() {
    Pilha p;
    iniciar(&p);

    push(&p, 1);
    push(&p, 2);
    push(&p, 3);
    push(&p, 4);
    push(&p, 5);

    printf("Pilha original: ");
    exibir(&p);

    inverterP(&p);

    printf("Pilha invertida: ");
    exibir(&p);

    return 0;
}
