//Desenvolva uma função para testar se duas pilhas P1 e P2 são iguais.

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

int pIguais(Pilha *p1, Pilha *p2) {
    if (p1->topo != p2->topo) return 0;

    for (int i = 0; i <= p1->topo; i++) {
        if (p1->dados[i] != p2->dados[i])
            return 0;
    }

    return 1;
}

int main() {
    Pilha p1, p2;
    iniciar(&p1);
    iniciar(&p2);

    push(&p1, 10);
    push(&p1, 20);
    push(&p1, 30);

    push(&p2, 10);
    push(&p2, 20);
    push(&p2, 30);

    if (pIguais(&p1, &p2))
        printf("As pilhas sao iguais.\n");
    else
        printf("As pilhas sao diferentes.\n");

    return 0;
}
