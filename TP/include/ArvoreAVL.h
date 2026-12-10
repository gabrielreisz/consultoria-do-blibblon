#ifndef ARVORE_AVL_H
#define ARVORE_AVL_H

#include "Vetor.h"

// Item devolvido pelas buscas do indice
struct ItemIndice {
    long long poder;
    int id;
};

// Cada no e um cliente. A chave e o par (poder, id), entao nao tem chave repetida
// e o percurso em ordem ja sai por poder e, no empate, por id.
struct NoAVL {
    long long poder;
    int id;
    int altura;
    NoAVL *esq, *dir;
};

class ArvoreAVL {
  public:
    ArvoreAVL() : comparacoes(0), rotacoes(0), raiz(nullptr), n(0) {}
    ~ArvoreAVL() { limpa(); }
    ArvoreAVL(const ArvoreAVL &) = delete;
    ArvoreAVL &operator=(const ArvoreAVL &) = delete;

    void insere(long long poder, int id);
    void remove(long long poder, int id);
    void faixa(long long min, long long max, Vetor<ItemIndice> &saida);  // em ordem
    void limpa();

    int tamanho() const { return n; }
    int altura() const { return alt(raiz); }
    long long bytes() const { return (long long)n * sizeof(NoAVL); }

    long long comparacoes, rotacoes;

  private:
    NoAVL *raiz;
    int n;

    static int alt(NoAVL *no) { return no ? no->altura : 0; }
    void atualiza(NoAVL *no);
    int compara(long long p1, int id1, long long p2, int id2);
    NoAVL *rotacaoDireita(NoAVL *y);
    NoAVL *rotacaoEsquerda(NoAVL *x);
    NoAVL *balanceia(NoAVL *no);
    NoAVL *insereRec(NoAVL *no, long long poder, int id);
    NoAVL *removeRec(NoAVL *no, long long poder, int id);
    void faixaRec(NoAVL *no, long long min, long long max, Vetor<ItemIndice> &saida);
    void destroi(NoAVL *no);
};

#endif
