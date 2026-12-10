#include "../include/Cliente.h"

// a build comeca zerada porque atributo que nao veio no C vale 0
// o ? : com 1 e so pra nao fazer new de tamanho 0 quando ainda nao tem atributo
Cliente::Cliente(int id, const std::string &nome, int nAtributos)
    : id(id), nome(nome), nAtributos(nAtributos), poder(0), ativo(true), noHash(nullptr) {
    build = new long long[nAtributos > 0 ? nAtributos : 1];
    for (int i = 0; i < nAtributos; i++) build[i] = 0;
}

Cliente::~Cliente() { delete[] build; }

// Se o atributo aparecer de novo no cadastro, sobrescreve (vale o ultimo)
void Cliente::defineValor(int atributo, long long valor) {
    if (atributo >= 0 && atributo < nAtributos) build[atributo] = valor;
}

// poder = soma da build inteira. Calcula uma vez so, no cadastro, porque a build nao muda depois
void Cliente::calculaPoder() {
    poder = 0;
    for (int i = 0; i < nAtributos; i++) poder += build[i];
}
