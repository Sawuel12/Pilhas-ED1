//Utilizando as operações de manipulação de pilhas vistas em sala, uma pilha auxiliar e
//uma variável do tipo TipoItem, escreva um procedimento que remove um item com chave
//c de uma posição qualquer de uma pilha. Note que você não tem acesso à estrutura interna
//da pilha (topo, item, etc), apenas às operações de manipulação.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int chave;
} TipoItem;

typedef struct No {
    TipoItem item;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void iniciar(Pilha* p) {
    p->topo = NULL;
}

int isEmpty(Pilha* p) {
    return (p->topo == NULL);
}

void push(Pilha* p, TipoItem item) {
    No* novo = (No*)malloc(sizeof(No));
    if (!novo) {
        printf("Erro de memória\n");
        exit(1);
    }
    novo->item = item;
    novo->prox = p->topo;
    p->topo = novo;
}

int pop(Pilha* p, TipoItem* item) {
    if (isEmpty(p)) return 0;
    No* temp = p->topo;
    *item = temp->item;
    p->topo = temp->prox;
    free(temp);
    return 1;
}

void imprimir(Pilha* p) {
    No* atual = p->topo;
    printf("Pilha (topo->base): ");
    while (atual != NULL) {
        printf("%d ", atual->item.chave);
        atual = atual->prox;
    }
    printf("\n");
}

void remover(Pilha* p, int c) {
    Pilha aux;
    iniciar(&aux);
    TipoItem item;
    int encontrado = 0;

    while (!isEmpty(p)) {
        pop(p, &item);
        if (item.chave == c && !encontrado) {
            encontrado = 1;
            continue;
        }
        push(&aux, item);
    }

    while (!isEmpty(&aux)) {
        pop(&aux, &item);
        push(p, item);
    }
}

int main() {
    Pilha p;
    iniciar(&p);

    TipoItem it;

    it.chave = 1; push(&p, it);
    it.chave = 2; push(&p, it);
    it.chave = 3; push(&p, it);
    it.chave = 4; push(&p, it);
    it.chave = 5; push(&p, it);

    imprimir(&p);  

    printf("Removendo o item com chave 3...\n");
    remover(&p, 3);

    imprimir(&p);

    return 0;
}
