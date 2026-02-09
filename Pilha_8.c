//Considero que um estacionamento da Rua Direita, em Trindade, é composto por uma
//única alameda que guarda até dez carros. Existe apenas uma entrada/saída no
//estacionamento, e esta extremidade da alameda dá acesso justamente à Rua Direita. Se
//chegar um cliente para retirar um carro que não seja o mais próximo da saída, todos os
//carros bloqueando seu caminho sairão do estacionamento. O carro do cliente será
//manobrado para fora do estacionamento, e os outros carros voltarão a ocupar a mesma
//sequência inicial. Escreva um programa que processe um grupo de linhas de entrada.
//Cada linha de entrada contém um ‘E’, de entrada, ou um ‘S’ de saída, e o número da placa
//do carro. Presume-se que os carros cheguem e partam na mesma ordem que entraram no
//estacionamento. O programa deve imprimir uma mensagem sempre que um carro chegar
//ou sair. Quando um carro chegar, a mensagem deve especificar se existe ou não vaga para
//o carro no estacionamento. Se não houver vaga, o carro partirá sem entrar no
//estacionamento. Quando um carro sair do estacionamento, a mensagem deverá incluir o
//número de vezes em que o carro foi manobrado para fora do estacionamento para permitir
//que os outros carros saíssem.

#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct {
    int placa;
    int manobras;
} Carro;

typedef struct {
    Carro carros[MAX];
    int topo;
} Estacionamento;

void iniciar(Estacionamento *e) {
    e->topo = -1;
}

int pVazio(Estacionamento *e) {
    return e->topo == -1;
}

int pCheio(Estacionamento *e) {
    return e->topo == MAX - 1;
}

int empilhar(Estacionamento *e, Carro c) {
    if (pCheio(e)) return 0;
    e->carros[++(e->topo)] = c;
    return 1;
}

int desempilhar(Estacionamento *e, Carro *c) {
    if (pVazio(e)) return 0;
    *c = e->carros[(e->topo)--];
    return 1;
}

int procurar(Estacionamento *e, int placa) {
    for (int i = e->topo; i >= 0; i--) {
        if (e->carros[i].placa == placa) return i;
    }
    return -1;
}

void move(Estacionamento *origem, Estacionamento *destino, int atePos) {
    Carro temp;
    for (int i = origem->topo; i > atePos; i--) {
        desempilhar(origem, &temp);
        temp.manobras++; 
        empilhar(destino, temp);
    }
}

void realoca(Estacionamento *origem, Estacionamento *destino) {
    Carro temp;
    while (!pVazio(origem)) {
        desempilhar(origem, &temp);
        empilhar(destino, temp);
    }
}

int main() {
    Estacionamento estacionamento;
    iniciar(&estacionamento);

    char operacao;
    int placa;

    while (scanf(" %c %d", &operacao, &placa) == 2) {
        if (operacao == 'E') {
            if (pCheio(&estacionamento)) {
                printf("Carro %d nao entrou: estacionamento cheio\n", placa);
            } else {
                Carro novo = {placa, 0};
                empilhar(&estacionamento, novo);
                printf("Carro %d entrou\n", placa);
            }
        } else if (operacao == 'S') {
            int pos = procurar(&estacionamento, placa);
            if (pos == -1) {
                printf("Carro %d nao esta no estacionamento\n", placa);
                continue;
            }

            Estacionamento aux;
            iniciar(&aux);
            move(&estacionamento, &aux, pos);

            Carro saindo;
            desempilhar(&estacionamento, &saindo);
            printf("Carro %d saiu apos %d manobras\n", saindo.placa, saindo.manobras);

            realoca(&aux, &estacionamento); 
        }
    }

    return 0;
}
