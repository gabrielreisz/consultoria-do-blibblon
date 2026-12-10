// Le os comandos da entrada padrao (o VPL roda ./tp2.out < arquivo).
// Argumentos opcionais, so para os experimentos:
//   --bfs    responde CC com busca em largura no mapa (sem ele usa union-find)
//   --stats  escreve no stderr uma linha CSV por comando com tempo e contadores
#include <chrono>
#include <cstring>
#include <iostream>
#include "../include/Sistema.h"

int main(int argc, char **argv) {
    bool bfs = false, stats = false;
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--bfs")) bfs = true;
        else if (!std::strcmp(argv[i], "--stats")) stats = true;
    }

    // deixa o cin/cout mais rapidos (depois disso nao pode misturar com printf/scanf)
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Sistema s(bfs);
    if (stats)
        std::cerr << "op,modo,tempo_ns,comp_avl,rot_avl,comp_hash,colisoes,altura,"
                     "grupos,baldes,passos_uf,visitadas_bfs,bytes_indice\n";

    std::string op;
    // le so o nome do comando, quem le o resto da linha e o Sistema
    while (std::cin >> op) {
        if (!stats) {
            s.executa(op, std::cin, std::cout);
            continue;
        }
        // com --stats guarda os contadores antes, roda o comando e escreve a diferenca
        long long ca = s.indice.avl.comparacoes, ra = s.indice.avl.rotacoes;
        long long ch = s.indice.hash.comparacoes, co = s.indice.hash.colisoes;
        long long uf = s.conjuntos.passos, vb = s.mapa.visitadas;
        auto t0 = std::chrono::steady_clock::now();
        s.executa(op, std::cin, std::cout);
        auto t1 = std::chrono::steady_clock::now();
        long long ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
        std::cerr << op << ',' << s.indice.getModo() << ',' << ns << ','
                  << s.indice.avl.comparacoes - ca << ',' << s.indice.avl.rotacoes - ra << ','
                  << s.indice.hash.comparacoes - ch << ',' << s.indice.hash.colisoes - co << ','
                  << s.indice.avl.altura() << ',' << s.indice.hash.numGrupos() << ','
                  << s.indice.hash.numBaldes() << ',' << s.conjuntos.passos - uf << ','
                  << s.mapa.visitadas - vb << ',' << s.indice.bytes() << '\n';
    }
    return 0;
}
