#ifndef SISTEMA_H
#define SISTEMA_H

#include <iostream>
#include <string>
#include "Cliente.h"
#include "ConjuntosDisjuntos.h"
#include "FilaPrioridade.h"
#include "Indice.h"
#include "Mapa.h"
#include "Vetor.h"

// Junta todos os TADs e executa um comando da entrada por vez.
class Sistema {
  public:
    explicit Sistema(bool usaBFS) : usaBFS(usaBFS) {}
    ~Sistema();
    Sistema(const Sistema &) = delete;
    Sistema &operator=(const Sistema &) = delete;

    void executa(const std::string &op, std::istream &in, std::ostream &out);

    Vetor<Atributo> atributos;
    Vetor<Cliente *> clientes;  // clientes[id], inclusive os encerrados
    Indice indice;
    Mapa mapa;
    ConjuntosDisjuntos conjuntos;
    FilaPrioridade fila;

  private:
    bool usaBFS;                   // CC pela busca em largura em vez do union-find
    Vetor<ItemIndice> resultado;   // reaproveitado nas buscas pra nao alocar toda hora

    void modo(std::istream &in, std::ostream &out);
    void cadastraAtributo(std::istream &in, std::ostream &out);
    void cadastraCliente(std::istream &in, std::ostream &out);
    void encerra(std::istream &in, std::ostream &out);
    void buscaPoder(std::istream &in, std::ostream &out);
    void buscaFaixa(std::istream &in, std::ostream &out);
    void cadastraRegiao(std::istream &in, std::ostream &out);
    void cadastraRota(std::istream &in, std::ostream &out);
    void conectividade(std::istream &in, std::ostream &out);
    void entraFila(std::istream &in, std::ostream &out);
    void atende(std::istream &in, std::ostream &out);
};

#endif
