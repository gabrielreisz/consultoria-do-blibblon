#include "../include/Indice.h"

// todas as funcoes daqui so olham o modo e chamam a estrutura certa
// o resto do programa nem sabe se ta usando AVL ou hash
void Indice::insere(Cliente *c) {
    if (modo == 'A')
        avl.insere(c->poder, c->id);
    else
        hash.insere(c);
}

void Indice::remove(Cliente *c) {
    if (modo == 'A')
        avl.remove(c->poder, c->id);
    else
        hash.remove(c);
}

// na AVL nao tem busca exata separada, e uma faixa de um valor so
void Indice::buscaExata(long long poder, Vetor<ItemIndice> &saida) {
    if (modo == 'A')
        avl.faixa(poder, poder, saida);
    else
        hash.buscaExata(poder, saida);
}

void Indice::faixa(long long min, long long max, Vetor<ItemIndice> &saida) {
    if (modo == 'A')
        avl.faixa(min, max, saida);
    else
        hash.faixa(min, max, saida);
}

// Tira tudo da estrutura atual e coloca na nova. O que define quem esta ativo
// e o proprio indice, entao copio dele e nao da lista de clientes.
void Indice::migra(char novoModo, Vetor<Cliente *> &clientes) {
    // se ja ta no modo pedido nao faz nada (o E A do comeco da entrada cai aqui)
    if (novoModo == modo) return;

    Vetor<ItemIndice> itens;
    if (modo == 'A') {
        // em ordem de (poder, id): na hash os ids de cada grupo ja entram ordenados
        // esses dois numeros sao o menor e o maior long long, ou seja, pega todo mundo
        avl.faixa(-9223372036854775807LL - 1, 9223372036854775807LL, itens);
        avl.limpa();
        for (int i = 0; i < itens.tamanho(); i++) hash.insere(clientes[itens[i].id]);
    } else {
        hash.todos(itens);
        hash.limpa();
        for (int i = 0; i < itens.tamanho(); i++) {
            clientes[itens[i].id]->noHash = nullptr;  // o no foi apagado no limpa
            avl.insere(itens[i].poder, itens[i].id);
        }
    }
    modo = novoModo;
}
