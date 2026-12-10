#include "../include/Mapa.h"

// cada regiao tem uma lista encadeada de rotas, tem que passar em todas dando delete
Mapa::~Mapa() {
    for (int i = 0; i < adj.tamanho(); i++) {
        Rota *r = adj[i];
        while (r != nullptr) {
            Rota *prox = r->prox;
            delete r;
            r = prox;
        }
    }
}

// regiao nova comeca sem rota nenhuma (cabeca da lista = nullptr). O id e a posicao no vetor
int Mapa::adicionaRegiao(const std::string &nome) {
    nomes.adiciona(nome);
    adj.adiciona(nullptr);
    return nomes.tamanho() - 1;
}

// Mao dupla: coloca a rota na lista das duas regioes
// insiro na cabeca da lista porque e O(1), a ordem das rotas nao importa pra nada
void Mapa::adicionaRota(int a, int b, int custo) {
    Rota *ida = new Rota;
    ida->destino = b;
    ida->custo = custo;
    ida->prox = adj[a];
    adj[a] = ida;

    Rota *volta = new Rota;
    volta->destino = a;
    volta->custo = custo;
    volta->prox = adj[b];
    adj[b] = volta;

    nRotas++;
}

// BFS normal: uma fila de regioes pra visitar e o vetor visto pra nao passar duas vezes na mesma
// a fila e so um array com ini e fim, cada regiao entra no maximo uma vez entao cabe em n posicoes
// isso nao roda no VPL, e so pro experimento comparando com o union-find
bool Mapa::alcanca(int a, int b) {
    if (a == b) return true;
    int n = numRegioes();
    bool *visto = new bool[n];
    int *fila = new int[n];
    for (int i = 0; i < n; i++) visto[i] = false;

    int ini = 0, fim = 0;
    fila[fim++] = a;
    visto[a] = true;
    bool achou = false;
    while (ini < fim && !achou) {
        int u = fila[ini++];
        visitadas++;
        for (Rota *r = adj[u]; r != nullptr; r = r->prox) {
            int v = r->destino;
            if (visto[v]) continue;
            // achou o destino, ja pode parar
            if (v == b) {
                achou = true;
                break;
            }
            visto[v] = true;
            fila[fim++] = v;
        }
    }
    delete[] visto;
    delete[] fila;
    return achou;
}

long long Mapa::bytes() const {
    return nomes.bytes() + adj.bytes() + 2LL * nRotas * sizeof(Rota);
}
