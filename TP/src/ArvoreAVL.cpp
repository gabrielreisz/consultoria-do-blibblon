#include "../include/ArvoreAVL.h"

// altura de um no = 1 + altura do filho mais alto (no nulo tem altura 0, ver alt no .h)
void ArvoreAVL::atualiza(NoAVL *no) {
    int he = alt(no->esq), hd = alt(no->dir);
    no->altura = 1 + (he > hd ? he : hd);
}

// -1 se (p1,id1) < (p2,id2), 0 se igual, 1 se maior
// a chave e o par (poder, id). Desempatando pelo id nunca tem duas chaves iguais
// e o percurso em ordem ja sai do jeito que o BF pede (por poder e depois por id)
int ArvoreAVL::compara(long long p1, int id1, long long p2, int id2) {
    comparacoes++;
    if (p1 != p2) return p1 < p2 ? -1 : 1;
    if (id1 != id2) return id1 < id2 ? -1 : 1;
    return 0;
}

// y tem filho esquerdo x. x sobe, y vira filho direito de x
// e a subarvore direita de x passa a ser a esquerda de y.
// atualizo a altura do y antes porque ele agora e filho do x, e a altura do x depende da dele
NoAVL *ArvoreAVL::rotacaoDireita(NoAVL *y) {
    NoAVL *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    atualiza(y);  // y desceu, atualiza ele primeiro
    atualiza(x);
    rotacoes++;
    return x;
}

// espelho da rotacao direita: o filho direito sobe e o x desce pra esquerda dele
NoAVL *ArvoreAVL::rotacaoEsquerda(NoAVL *x) {
    NoAVL *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualiza(x);
    atualiza(y);
    rotacoes++;
    return y;
}

// fb = fator de balanceamento = altura(esq) - altura(dir). Na AVL tem que ficar entre -1 e 1
// se sair disso rotaciona. Os casos EE e DD resolvem com uma rotacao so,
// ED e DE precisam de duas (primeiro no filho, depois no proprio no)
NoAVL *ArvoreAVL::balanceia(NoAVL *no) {
    atualiza(no);
    int fb = alt(no->esq) - alt(no->dir);
    if (fb > 1) {
        // pesado pra esquerda; se o filho pende pra direita e caso esq-dir (rotacao dupla)
        if (alt(no->esq->esq) < alt(no->esq->dir)) no->esq = rotacaoEsquerda(no->esq);
        return rotacaoDireita(no);
    }
    // pesado pra direita, mesma coisa so que invertida
    if (fb < -1) {
        if (alt(no->dir->dir) < alt(no->dir->esq)) no->dir = rotacaoDireita(no->dir);
        return rotacaoEsquerda(no);
    }
    return no;
}

// insercao de BST normal (menor pra esquerda, maior pra direita) e na volta da recursao
// cada no do caminho chama balanceia. Por isso devolve quem ficou de raiz daquela subarvore
NoAVL *ArvoreAVL::insereRec(NoAVL *no, long long poder, int id) {
    // chegou numa posicao vazia, o no novo entra aqui (sempre como folha)
    if (no == nullptr) {
        NoAVL *novo = new NoAVL;
        novo->poder = poder;
        novo->id = id;
        novo->altura = 1;
        novo->esq = novo->dir = nullptr;
        n++;
        return novo;
    }
    int c = compara(poder, id, no->poder, no->id);
    if (c < 0)
        no->esq = insereRec(no->esq, poder, id);
    else if (c > 0)
        no->dir = insereRec(no->dir, poder, id);
    else
        return no;  // ja existe
    return balanceia(no);
}

// raiz = ... porque a raiz pode mudar depois de uma rotacao
void ArvoreAVL::insere(long long poder, int id) { raiz = insereRec(raiz, poder, id); }

// primeiro acha o no igual numa BST e depois ve quantos filhos ele tem
// na volta rebalanceia igual a insercao. Aqui pode precisar rotacionar em varios niveis,
// na insercao e no maximo uma vez (simples ou dupla)
NoAVL *ArvoreAVL::removeRec(NoAVL *no, long long poder, int id) {
    if (no == nullptr) return nullptr;
    int c = compara(poder, id, no->poder, no->id);
    if (c < 0) {
        no->esq = removeRec(no->esq, poder, id);
    } else if (c > 0) {
        no->dir = removeRec(no->dir, poder, id);
    } else {
        if (no->esq == nullptr || no->dir == nullptr) {
            // zero ou um filho: o filho (ou nullptr) toma o lugar
            NoAVL *filho = no->esq ? no->esq : no->dir;
            delete no;
            n--;
            return filho;
        }
        // dois filhos: copia o sucessor (menor da direita) e remove ele la embaixo
        NoAVL *suc = no->dir;
        while (suc->esq != nullptr) suc = suc->esq;
        no->poder = suc->poder;
        no->id = suc->id;
        no->dir = removeRec(no->dir, suc->poder, suc->id);
    }
    return balanceia(no);
}

void ArvoreAVL::remove(long long poder, int id) { raiz = removeRec(raiz, poder, id); }

// Percurso em ordem cortando os galhos que nao podem ter nada na faixa
void ArvoreAVL::faixaRec(NoAVL *no, long long min, long long max, Vetor<ItemIndice> &saida) {
    if (no == nullptr) return;
    comparacoes++;
    // so vale descer pra esquerda se esse no ainda e >= min (na esquerda so tem menores)
    // >= e nao > porque pode ter cliente com o mesmo poder dos dois lados (quem desempata e o id)
    if (no->poder >= min) faixaRec(no->esq, min, max, saida);
    if (no->poder >= min && no->poder <= max) {
        ItemIndice it;
        it.poder = no->poder;
        it.id = no->id;
        saida.adiciona(it);
    }
    // e pra direita so se ainda e <= max
    if (no->poder <= max) faixaRec(no->dir, min, max, saida);
}

// o BP no modo A usa essa mesma funcao com min = max = poder
void ArvoreAVL::faixa(long long min, long long max, Vetor<ItemIndice> &saida) {
    if (min > max) return;
    faixaRec(raiz, min, max, saida);
}

// pos-ordem: apaga os filhos antes do pai, senao perderia os ponteiros deles
void ArvoreAVL::destroi(NoAVL *no) {
    if (no == nullptr) return;
    destroi(no->esq);
    destroi(no->dir);
    delete no;
}

void ArvoreAVL::limpa() {
    destroi(raiz);
    raiz = nullptr;
    n = 0;
}
