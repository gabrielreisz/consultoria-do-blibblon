#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>

struct Atributo {
    int id;
    std::string nome;
};

struct NoId; // no da tabela hash (definido em TabelaHash.h)

class Cliente {
  public:
    int id;
    std::string nome;
    long long *build;  // build[a] = valor no atributo a
    int nAtributos;    // atributos que existiam no cadastro (os novos valem 0)
    long long poder;
    bool ativo;
    NoId *noHash;      // onde o cliente esta na hash (so usado no modo H)

    Cliente(int id, const std::string &nome, int nAtributos);
    ~Cliente();
    Cliente(const Cliente &) = delete;
    Cliente &operator=(const Cliente &) = delete;

    void defineValor(int atributo, long long valor);
    void calculaPoder();
};

#endif
