#ifndef INDICE_H
#define INDICE_H

#include "ArvoreAVL.h"
#include "Cliente.h"
#include "TabelaHash.h"
#include "Vetor.h"

// Indice dos clientes ativos pelo poder. O resto do programa so conversa com
// esta classe; ela decide se usa a AVL (modo A) ou a hash (modo H).
class Indice {
  public:
    Indice() : modo('A') {}

    // Comando E. Precisa da lista de clientes pra achar o Cliente* de cada id.
    void migra(char novoModo, Vetor<Cliente *> &clientes);

    void insere(Cliente *c);
    void remove(Cliente *c);
    void buscaExata(long long poder, Vetor<ItemIndice> &saida);
    void faixa(long long min, long long max, Vetor<ItemIndice> &saida);

    char getModo() const { return modo; }
    int tamanho() const { return modo == 'A' ? avl.tamanho() : hash.tamanho(); }
    long long bytes() const { return modo == 'A' ? avl.bytes() : hash.bytes(); }

    ArvoreAVL avl;
    TabelaHash hash;

  private:
    char modo;
};

#endif
