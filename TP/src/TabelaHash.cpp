#include "../include/TabelaHash.h"

// comeca com 16 baldes vazios e vai dobrando conforme precisa
TabelaHash::TabelaHash() : comparacoes(0), colisoes(0), m(16), bits(4), nGrupos(0), n(0) {
    baldes = new Grupo *[m];
    for (int i = 0; i < m; i++) baldes[i] = nullptr;
}

TabelaHash::~TabelaHash() {
    limpa();
    delete[] baldes;
}

// Hash multiplicativo (Knuth): multiplica pela constante 2^64/phi e pega os
// bits mais altos. Espalha bem ate poderes seguidos e funciona com negativo.
// o >> (64 - bits) pega os bits de cima do produto, que da um numero de 0 ate m-1
// nao usei poder % m porque o poder pode ser negativo e % de negativo da negativo em C++
int TabelaHash::espalha(long long poder) const {
    unsigned long long x = (unsigned long long)poder;
    x *= 11400714819323198485ULL;
    return (int)(x >> (64 - bits));
}

// procura na lista do balde certo o grupo com esse poder. Se nao tem, devolve nullptr
Grupo *TabelaHash::acha(long long poder) {
    for (Grupo *g = baldes[espalha(poder)]; g != nullptr; g = g->prox) {
        comparacoes++;
        if (g->poder == poder) return g;
    }
    return nullptr;
}

// Dobra os baldes e religa os grupos. Os grupos nao sao recriados,
// entao os ponteiros noHash dos clientes continuam valendo.
void TabelaHash::redimensiona(int novosBits) {
    Grupo **velhos = baldes;
    int mVelho = m;
    bits = novosBits;
    m = 1 << bits;
    baldes = new Grupo *[m];
    for (int i = 0; i < m; i++) baldes[i] = nullptr;
    // cada grupo vai pro balde novo dele (o espalha da outro numero porque bits mudou)
    for (int i = 0; i < mVelho; i++) {
        Grupo *g = velhos[i];
        while (g != nullptr) {
            Grupo *prox = g->prox;
            int b = espalha(g->poder);
            g->prox = baldes[b];
            baldes[b] = g;
            g = prox;
        }
    }
    delete[] velhos;
}

// se ja existe grupo desse poder so coloca o id nele. Se nao, cria o grupo
// (e antes ve se a tabela precisa crescer)
void TabelaHash::insere(Cliente *c) {
    Grupo *g = acha(c->poder);
    if (g == nullptr) {
        // fator de carga maximo 0.75 (grupos / baldes)
        if ((long long)(nGrupos + 1) * 4 > (long long)m * 3) redimensiona(bits + 1);
        int b = espalha(c->poder);
        if (baldes[b] != nullptr) colisoes++;
        // grupo novo entra na cabeca da lista do balde
        g = new Grupo;
        g->poder = c->poder;
        g->primeiro = g->ultimo = nullptr;
        g->qtd = 0;
        g->prox = baldes[b];
        baldes[b] = g;
        nGrupos++;
    }

    NoId *novo = new NoId;
    novo->id = c->id;
    novo->grupo = g;

    // Os ids chegam em ordem crescente, entao quase sempre entra no fim.
    // Mesmo assim volto do fim ate achar o lugar, pra lista ficar ordenada.
    NoId *depois = g->ultimo;
    while (depois != nullptr && depois->id > c->id) depois = depois->ant;
    novo->ant = depois;
    novo->prox = depois ? depois->prox : g->primeiro;
    if (novo->prox) novo->prox->ant = novo; else g->ultimo = novo;
    if (depois) depois->prox = novo; else g->primeiro = novo;

    g->qtd++;
    n++;
    // guardo no cliente onde ficou o no dele, e isso que deixa a remocao O(1)
    c->noHash = novo;
}

// O cliente sabe onde esta o no dele, entao a remocao nao precisa procurar na lista.
void TabelaHash::remove(Cliente *c) {
    NoId *no = c->noHash;
    if (no == nullptr) return;
    Grupo *g = no->grupo;

    // tira o no da lista dupla. Se ele era o primeiro ou o ultimo do grupo
    // tem que arrumar o primeiro/ultimo tambem
    if (no->ant) no->ant->prox = no->prox; else g->primeiro = no->prox;
    if (no->prox) no->prox->ant = no->ant; else g->ultimo = no->ant;
    delete no;
    c->noHash = nullptr;
    g->qtd--;
    n--;

    if (g->qtd == 0) {
        // grupo vazio sai do balde
        int b = espalha(g->poder);
        // p aponta pro ponteiro que chega no grupo (o proprio baldes[b] ou o prox de outro grupo)
        // assim tirar da cabeca ou do meio da lista e o mesmo codigo
        Grupo **p = &baldes[b];
        while (*p != g) p = &(*p)->prox;
        *p = g->prox;
        delete g;
        nGrupos--;
    }
}

// copia os ids do grupo pra saida, eles ja estao em ordem crescente
void TabelaHash::copiaGrupo(Grupo *g, Vetor<ItemIndice> &saida) {
    for (NoId *no = g->primeiro; no != nullptr; no = no->prox) {
        ItemIndice it;
        it.poder = g->poder;
        it.id = no->id;
        saida.adiciona(it);
    }
}

// BP no modo H: acha o grupo e copia, nao precisa ordenar nada
void TabelaHash::buscaExata(long long poder, Vetor<ItemIndice> &saida) {
    Grupo *g = acha(poder);
    if (g != nullptr) copiaGrupo(g, saida);
}

// Merge sort dos grupos pelo poder (nao posso usar std::sort)
// intervalo [ini, fim) com o fim aberto. Divide no meio, ordena as metades e intercala no aux
static void ordenaGrupos(Grupo **v, Grupo **aux, int ini, int fim, long long &comp) {
    if (fim - ini <= 1) return;
    int meio = (ini + fim) / 2;
    ordenaGrupos(v, aux, ini, meio, comp);
    ordenaGrupos(v, aux, meio, fim, comp);
    int i = ini, j = meio, k = ini;
    while (i < meio && j < fim) {
        comp++;
        if (v[i]->poder <= v[j]->poder) aux[k++] = v[i++];
        else aux[k++] = v[j++];
    }
    while (i < meio) aux[k++] = v[i++];
    while (j < fim) aux[k++] = v[j++];
    for (k = ini; k < fim; k++) v[k] = aux[k];
}

// A hash nao tem ordem, entao a faixa tem duas estrategias:
// faixa estreita: testa cada poder de min ate max (ja sai em ordem);
// faixa larga: varre todos os baldes, separa os grupos da faixa e ordena.
void TabelaHash::faixa(long long min, long long max, Vetor<ItemIndice> &saida) {
    if (min > max || nGrupos == 0) return;
    // largura em unsigned pra nao estourar se min e max forem muito grandes
    unsigned long long largura = (unsigned long long)max - (unsigned long long)min;

    if (largura < (unsigned long long)nGrupos) {
        // o for nao tem condicao e sai pelo break no p == max porque, se max fosse o maior
        // long long, o p++ estouraria antes do laco terminar
        for (long long p = min;; p++) {
            Grupo *g = acha(p);
            if (g != nullptr) copiaGrupo(g, saida);
            if (p == max) break;
        }
        return;
    }

    // faixa larga: separa os grupos que estao dentro da faixa, ordena por poder e copia
    Grupo **sel = new Grupo *[nGrupos];
    int k = 0;
    for (int i = 0; i < m; i++) {
        for (Grupo *g = baldes[i]; g != nullptr; g = g->prox) {
            comparacoes++;
            if (g->poder >= min && g->poder <= max) sel[k++] = g;
        }
    }
    Grupo **aux = new Grupo *[k > 0 ? k : 1];
    ordenaGrupos(sel, aux, 0, k, comparacoes);
    for (int i = 0; i < k; i++) copiaGrupo(sel[i], saida);
    delete[] aux;
    delete[] sel;
}

// so a migracao usa, a ordem nao importa porque a AVL ordena sozinha
void TabelaHash::todos(Vetor<ItemIndice> &saida) {
    for (int i = 0; i < m; i++)
        for (Grupo *g = baldes[i]; g != nullptr; g = g->prox) copiaGrupo(g, saida);
}

// apaga todos os nos de id e todos os grupos mas deixa o vetor de baldes (o destrutor apaga)
// os clientes ficam com noHash apontando pra lixo, quem chama tem que zerar (o migra faz isso)
void TabelaHash::limpa() {
    for (int i = 0; i < m; i++) {
        Grupo *g = baldes[i];
        while (g != nullptr) {
            NoId *no = g->primeiro;
            while (no != nullptr) {
                NoId *prox = no->prox;
                delete no;
                no = prox;
            }
            Grupo *prox = g->prox;
            delete g;
            g = prox;
        }
        baldes[i] = nullptr;
    }
    nGrupos = 0;
    n = 0;
}

// estimativa de memoria, so pros experimentos
long long TabelaHash::bytes() const {
    return (long long)m * sizeof(Grupo *) + (long long)nGrupos * sizeof(Grupo) +
           (long long)n * sizeof(NoId);
}
