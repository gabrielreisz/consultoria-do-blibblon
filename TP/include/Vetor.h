#ifndef VETOR_H
#define VETOR_H

// Vetor que cresce sozinho (dobra a capacidade quando enche).
// Uso no lugar do std::vector, que e proibido no TP.
template <typename T>
class Vetor {
  public:
    Vetor() : dados(nullptr), n(0), cap(0) {}
    ~Vetor() { delete[] dados; }

    // Nao deixo copiar sem querer (copiaria so o ponteiro e daria double free)
    Vetor(const Vetor &) = delete;
    Vetor &operator=(const Vetor &) = delete;

    // se encheu, dobra o tamanho antes de colocar. Dobrar (e nao somar 1) e o que deixa
    // a insercao O(1) amortizado, porque as copias somam menos de 2n no total
    void adiciona(const T &x) {
        if (n == cap) cresce(cap == 0 ? 4 : cap * 2);
        dados[n++] = x;
    }

    // so diminui o n, o espaco continua alocado e o proximo adiciona reaproveita
    void removeUltimo() { n--; }
    // zera o tamanho mas nao libera a memoria, da pra reusar o vetor sem new de novo
    void limpa() { n = 0; }

    T &operator[](int i) { return dados[i]; }
    const T &operator[](int i) const { return dados[i]; }
    T &ultimo() { return dados[n - 1]; }

    int tamanho() const { return n; }
    bool vazio() const { return n == 0; }
    long long bytes() const { return (long long)cap * sizeof(T); }

    // Garante espaco para pelo menos c elementos
    void reserva(int c) {
        if (c > cap) cresce(c);
    }

  private:
    T *dados;
    int n, cap;

    // aloca o novo, copia um por um e apaga o velho. E O(n), mas acontece poucas vezes
    void cresce(int novaCap) {
        T *novo = new T[novaCap];
        for (int i = 0; i < n; i++) novo[i] = dados[i];
        delete[] dados;
        dados = novo;
        cap = novaCap;
    }
};

#endif
