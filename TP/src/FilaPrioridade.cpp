#include "../include/FilaPrioridade.h"

// a deve ser atendido antes de b?
// maior prioridade ganha, e se empatar ganha o menor id
// se pedirem pra mudar o criterio da fila (ex: empate pelo maior id) e so mexer aqui
bool FilaPrioridade::antes(const Espera &a, const Espera &b) {
    comparacoes++;
    if (a.prioridade != b.prioridade) return a.prioridade > b.prioridade;
    return a.id < b.id;
}

// sobe o elemento da posicao i enquanto ele for 'antes' do pai. O pai de i e (i-1)/2
// para quando chega na raiz ou quando o pai ja e melhor que ele
void FilaPrioridade::sobe(int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (!antes(heap[i], heap[pai])) break;
        Espera tmp = heap[i];
        heap[i] = heap[pai];
        heap[pai] = tmp;
        i = pai;
    }
}

// desce o elemento i trocando com o MELHOR dos dois filhos (2i+1 e 2i+2)
// se trocasse com o filho pior, ele viraria pai do melhor e o heap ficaria errado
void FilaPrioridade::desce(int i) {
    int n = heap.tamanho();
    while (true) {
        int esq = 2 * i + 1, dir = 2 * i + 2, melhor = i;
        if (esq < n && antes(heap[esq], heap[melhor])) melhor = esq;
        if (dir < n && antes(heap[dir], heap[melhor])) melhor = dir;
        if (melhor == i) break;
        Espera tmp = heap[i];
        heap[i] = heap[melhor];
        heap[melhor] = tmp;
        i = melhor;
    }
}

// coloca no fim do vetor (a ultima folha) e sobe ate o lugar certo, O(log n)
void FilaPrioridade::insere(int id, long long prioridade) {
    Espera e;
    e.id = id;
    e.prioridade = prioridade;
    heap.adiciona(e);
    sobe(heap.tamanho() - 1);
}

// o topo (posicao 0) e sempre o proximo a ser atendido. Pego ele, jogo o ultimo
// no lugar e faco descer. Quem chama tem que ver antes se a fila nao ta vazia
Espera FilaPrioridade::retira() {
    Espera topo = heap[0];
    heap[0] = heap.ultimo();
    heap.removeUltimo();
    if (!heap.vazio()) desce(0);
    return topo;
}
