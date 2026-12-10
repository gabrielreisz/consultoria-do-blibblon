#ifndef CONJUNTOS_DISJUNTOS_H
#define CONJUNTOS_DISJUNTOS_H

#include "Vetor.h"

// Union-Find: cada regiao aponta para um pai, a raiz e o representante.
// Uniao por rank + compressao de caminho.
class ConjuntosDisjuntos {
  public:
    ConjuntosDisjuntos() : passos(0) {}

    int adiciona();  // cria um conjunto unitario e devolve o id
    int encontra(int x);
    void une(int a, int b);
    bool mesmoConjunto(int a, int b) { return encontra(a) == encontra(b); }
    long long bytes() const { return pai.bytes() + rank.bytes(); }

    long long passos;  // quantos pais foram seguidos (para os experimentos)

  private:
    Vetor<int> pai;
    Vetor<int> rank;
};

#endif
