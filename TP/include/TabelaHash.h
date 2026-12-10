#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include "ArvoreAVL.h"  // ItemIndice
#include "Cliente.h"
#include "Vetor.h"

struct Grupo;

// Um cliente dentro do grupo (lista duplamente encadeada, ordenada por id)
struct NoId {
    int id;
    NoId *ant, *prox;
    Grupo *grupo;
};

// Todos os clientes com o mesmo poder ficam no mesmo grupo.
// Os grupos que caem no mesmo balde formam uma lista (encadeamento separado).
struct Grupo {
    long long poder;
    NoId *primeiro, *ultimo;
    int qtd;
    Grupo *prox;
};

class TabelaHash {
  public:
    TabelaHash();
    ~TabelaHash();
    TabelaHash(const TabelaHash &) = delete;
    TabelaHash &operator=(const TabelaHash &) = delete;

    void insere(Cliente *c);
    void remove(Cliente *c);
    void buscaExata(long long poder, Vetor<ItemIndice> &saida);
    void faixa(long long min, long long max, Vetor<ItemIndice> &saida);
    void todos(Vetor<ItemIndice> &saida);  // sem ordem, usado na migracao
    void limpa();

    int tamanho() const { return n; }
    int numGrupos() const { return nGrupos; }
    int numBaldes() const { return m; }
    long long bytes() const;

    long long comparacoes, colisoes;

  private:
    Grupo **baldes;
    int m;      // numero de baldes (sempre potencia de 2)
    int bits;   // m = 2^bits
    int nGrupos;
    int n;      // clientes

    int espalha(long long poder) const;
    Grupo *acha(long long poder);
    void redimensiona(int novosBits);
    void copiaGrupo(Grupo *g, Vetor<ItemIndice> &saida);
};

#endif
