#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include "Vetor.h"

struct Espera {
    long long prioridade;
    int id;
};

// Heap de maximo guardado num vetor: filhos de i ficam em 2i+1 e 2i+2.
// No topo fica quem tem maior prioridade (empate: menor id).
class FilaPrioridade {
  public:
    FilaPrioridade() : comparacoes(0) {}

    void insere(int id, long long prioridade);
    Espera retira();  // so chamar se nao estiver vazia
    int tamanho() const { return heap.tamanho(); }
    bool vazia() const { return heap.vazio(); }
    long long bytes() const { return heap.bytes(); }

    long long comparacoes;

  private:
    Vetor<Espera> heap;

    bool antes(const Espera &a, const Espera &b);
    void sobe(int i);
    void desce(int i);
};

#endif
