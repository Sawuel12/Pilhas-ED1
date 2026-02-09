//Faça o esquema de uma implementação seqüencial e estática de uma pilha e descreva seu funcionamento.

#include <stdio.h>
#define MAX 100

typedef struct {
    int dados[MAX];  //vetor de armazenamento fixo
    int topo;  //topo da pilha
} Pilha;

void iniciar(Pilha *p) {
    p->topo = -1;  //inicializa a pilha
}

int pVazia(Pilha *p) {
    return p->topo == -1;  //verifica se a pilha está vazia
}

int pCheia(Pilha *p) {
    return p->topo == MAX - 1;  //verifica se a pilha está cheia
}

int push(Pilha *p, int elemento) {
    if (pCheia(p)){
         return 0; //se a pilha estiver cheia da erro
    }
    p->dados[++p->topo] = elemento;
    return 1; //pilha n cheia insere elemento
}

int pop(Pilha *p, int *removido) {
    if (pVazia(p)){
         return 0;  //pilha vazia n retira elementos = erro
    }
    *removido = p->dados[p->topo--];
    return 1; //elemento retirado
}

int topo(Pilha *p, int *elemento) {  //consulta o elemento do topo
    if (pVazia(p)){
         return 0;
    }
    *elemento = p->dados[p->topo];
    return 1;
}

int main() {
    Pilha p;
    int valor;

    iniciar(&p);

    push(&p, 10);
    push(&p, 20);
    push(&p, 30);

    if (topo(&p, &valor))
        printf("Topo: %d\n", valor); 

    if (pop(&p, &valor))
        printf("Removido: %d\n", valor);

    if (topo(&p, &valor))
        printf("Novo topo: %d\n", valor); 

    return 0;
}
