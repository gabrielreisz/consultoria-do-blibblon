#include "../include/Sistema.h"

Sistema::~Sistema() {
    for (int i = 0; i < clientes.tamanho(); i++) delete clientes[i];
}

// o main le so o nome do comando, aqui escolhe a funcao e ela le o resto dos argumentos
void Sistema::executa(const std::string &op, std::istream &in, std::ostream &out) {
    if (op == "E") modo(in, out);
    else if (op == "A") cadastraAtributo(in, out);
    else if (op == "C") cadastraCliente(in, out);
    else if (op == "D") encerra(in, out);
    else if (op == "BP") buscaPoder(in, out);
    else if (op == "BF") buscaFaixa(in, out);
    else if (op == "R") cadastraRegiao(in, out);
    else if (op == "T") cadastraRota(in, out);
    else if (op == "CC") conectividade(in, out);
    else if (op == "F") entraFila(in, out);
    else if (op == "Z") atende(in, out);
    else {
        // comando desconhecido: ignora o resto da linha
        std::string lixo;
        std::getline(in, lixo);
    }
}

// E <modo>
void Sistema::modo(std::istream &in, std::ostream &out) {
    char m;
    in >> m;
    indice.migra(m, clientes);
    out << "E " << m << '\n';
}

// A <nome>
void Sistema::cadastraAtributo(std::istream &in, std::ostream &out) {
    Atributo a;
    in >> a.nome;
    a.id = atributos.tamanho();
    atributos.adiciona(a);
    out << "A " << a.id << '\n';
}

// C <nome> <k> <atributo valor>...
void Sistema::cadastraCliente(std::istream &in, std::ostream &out) {
    std::string nome;
    int k;
    in >> nome >> k;
    // o id do cliente e a posicao dele no vetor, por isso clientes.tamanho()
    Cliente *c = new Cliente(clientes.tamanho(), nome, atributos.tamanho());
    for (int i = 0; i < k; i++) {
        int atr;
        long long valor;
        in >> atr >> valor;
        c->defineValor(atr, valor);
    }
    c->calculaPoder();
    clientes.adiciona(c);
    indice.insere(c);
    out << "C " << c->id << ' ' << c->poder << '\n';
}

// D <id_cliente>
void Sistema::encerra(std::istream &in, std::ostream &out) {
    int id;
    in >> id;
    // o cliente nao e apagado, so sai do indice. O id continua valendo e o nome ainda vai pra saida
    // o if do ativo e so por seguranca, a entrada nunca encerra o mesmo cliente duas vezes
    Cliente *c = clientes[id];
    if (c->ativo) {
        indice.remove(c);
        c->ativo = false;
    }
    out << "D " << c->nome << ' ' << c->poder << '\n';
}

// BP <poder>
void Sistema::buscaPoder(std::istream &in, std::ostream &out) {
    long long p;
    in >> p;
    resultado.limpa();
    // resultado fica guardado no Sistema, so limpo ele em vez de criar outro vetor toda vez
    indice.buscaExata(p, resultado);
    out << "BP " << p;
    if (resultado.vazio()) out << " VAZIO";
    for (int i = 0; i < resultado.tamanho(); i++)
        out << " cliente_" << i + 1 << ' ' << resultado[i].id;
    out << '\n';
}

// BF <min> <max>
void Sistema::buscaFaixa(std::istream &in, std::ostream &out) {
    long long mn, mx;
    in >> mn >> mx;
    resultado.limpa();
    indice.faixa(mn, mx, resultado);
    out << "BF " << mn << ' ' << mx;
    if (resultado.vazio()) out << " VAZIO";
    for (int i = 0; i < resultado.tamanho(); i++)
        out << " cliente_" << i + 1 << ' ' << resultado[i].id << ' ' << resultado[i].poder;
    out << '\n';
}

// R <nome>
void Sistema::cadastraRegiao(std::istream &in, std::ostream &out) {
    std::string nome;
    in >> nome;
    int id = mapa.adicionaRegiao(nome);
    conjuntos.adiciona();  // regiao nova comeca sozinha no proprio conjunto
    out << "R " << id << '\n';
}

// T <regiao1> <regiao2> <custo>
void Sistema::cadastraRota(std::istream &in, std::ostream &out) {
    int a, b, custo;
    in >> a >> b >> custo;
    mapa.adicionaRota(a, b, custo);
    // alem de guardar a rota no mapa ja une os conjuntos, assim o CC fica pronto
    conjuntos.une(a, b);
    out << "T " << mapa.nome(a) << ' ' << mapa.nome(b) << ' ' << custo << '\n';
}

// CC <regiao1> <regiao2>
void Sistema::conectividade(std::istream &in, std::ostream &out) {
    int a, b;
    in >> a >> b;
    // normal e o union-find (mesma raiz = da pra chegar). O --bfs e so pro experimento
    bool liga = usaBFS ? mapa.alcanca(a, b) : conjuntos.mesmoConjunto(a, b);
    out << "CC " << mapa.nome(a) << ' ' << mapa.nome(b) << (liga ? " SIM" : " NAO") << '\n';
}

// F <id_cliente> <prioridade>
void Sistema::entraFila(std::istream &in, std::ostream &out) {
    int id;
    long long prioridade;
    in >> id >> prioridade;
    // o mesmo cliente pode entrar varias vezes, cada vez e uma entrada nova no heap
    fila.insere(id, prioridade);
    out << "F " << fila.tamanho() << '\n';
}

// Z <k>
void Sistema::atende(std::istream &in, std::ostream &out) {
    long long k;
    in >> k;
    long long atendidos = 0;
    std::string linha;
    // atende ate k ou ate a fila acabar. O numero de atendidos tem que sair na primeira linha,
    // entao monto a segunda linha numa string e so imprimo no final (e so se alguem foi atendido)
    while (atendidos < k && !fila.vazia()) {
        Espera e = fila.retira();
        atendidos++;
        if (atendidos > 1) linha += ' ';
        linha += "atendimento_" + std::to_string(atendidos) + ' ' + std::to_string(e.id) + ' ' +
                 std::to_string(e.prioridade);
    }
    out << "Z " << atendidos << '\n';
    if (atendidos > 0) out << linha << '\n';
}
