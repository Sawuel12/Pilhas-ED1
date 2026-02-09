//Desenvolva uma função para testar se uma pilha P1 tem mais elementos que uma pilha P2.

#include <stdio.h>
#define MAX 100

typedef struct {
    int dados[MAX];
    int topo;
} Pilha;

void iniciar(Pilha *p) {
    p->topo = -1;
}

int push(Pilha *p, int valor) {
    if (p->topo == MAX - 1) return 0;
    p->dados[++p->topo] = valor;
    return 1;
}

int pMaisEle(Pilha *p1, Pilha *p2) {
    return p1->topo > p2->topo;
}

int main() {
    Pilha p1, p2;
    iniciar(&p1);
    iniciar(&p2);

    push(&p1, 10);
    push(&p1, 20);
    push(&p1, 30);

    push(&p2, 1);
    push(&p2, 2);

    if (pMaisEle(&p1, &p2))
        printf("P1 tem mais elementos que P2.\n");
    else
        printf("P1 n tem mais elementos que P2.\n");

    return 0;
}
