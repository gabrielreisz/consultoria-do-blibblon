#include "../include/ConjuntosDisjuntos.h"

// regiao nova e pai dela mesma (e a raiz do proprio conjunto) e comeca com rank 0
int ConjuntosDisjuntos::adiciona() {
    int id = pai.tamanho();
    pai.adiciona(id);
    rank.adiciona(0);
    return id;
}

// acha o representante (a raiz) do conjunto de x
// fiz iterativo em vez de recursivo pra nao correr risco de estourar a pilha num caminho grande
int ConjuntosDisjuntos::encontra(int x) {
    // primeiro acha a raiz
    int raiz = x;
    while (pai[raiz] != raiz) {
        raiz = pai[raiz];
        passos++;
    }
    // depois faz todo mundo do caminho apontar direto pra raiz
    while (pai[x] != raiz) {
        int prox = pai[x];
        pai[x] = raiz;
        x = prox;
    }
    return raiz;
}

// junta os conjuntos de a e b. Se as raizes ja sao iguais eles ja estao ligados
// rank e mais ou menos a altura da arvore, pendurar a baixa na alta nao deixa ela crescer
void ConjuntosDisjuntos::une(int a, int b) {
    int ra = encontra(a), rb = encontra(b);
    if (ra == rb) return;
    // a arvore mais baixa vai pra baixo da mais alta
    if (rank[ra] < rank[rb]) {
        pai[ra] = rb;
    } else if (rank[ra] > rank[rb]) {
        pai[rb] = ra;
    } else {
        pai[rb] = ra;
        rank[ra]++;
    }
}
