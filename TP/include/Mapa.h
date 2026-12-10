#ifndef MAPA_H
#define MAPA_H

#include <string>
#include "Vetor.h"

struct Rota {
    int destino;
    int custo;
    Rota *prox;
};

// Grafo nao direcionado com lista de adjacencia (uma lista encadeada por regiao).
class Mapa {
  public:
    Mapa() : visitadas(0), nRotas(0) {}
    ~Mapa();
    Mapa(const Mapa &) = delete;
    Mapa &operator=(const Mapa &) = delete;

    int adicionaRegiao(const std::string &nome);
    void adicionaRota(int a, int b, int custo);
    const std::string &nome(int r) const { return nomes[r]; }
    int numRegioes() const { return nomes.tamanho(); }
    int numRotas() const { return nRotas; }

    // Busca em largura a partir de a. So e usada no experimento (--bfs);
    // o programa normal responde CC pelos conjuntos disjuntos.
    bool alcanca(int a, int b);

    long long bytes() const;
    long long visitadas;  // regioes tiradas da fila na BFS

  private:
    Vetor<std::string> nomes;
    Vetor<Rota *> adj;
    int nRotas;
};

#endif
