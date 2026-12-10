<h1 align="center">A Consultoria do Blibblon</h1>

<p align="center">
Índice de clientes que alterna entre árvore AVL e tabela hash em tempo de execução, com heap de prioridade e union-find, escrito em C++11 sem a biblioteca padrão.<br>
Trabalho prático 2 de Estruturas de Dados (DCC/UFMG, 2026/2).
</p>

<p align="center">
<img alt="C++11" src="https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white">
<img alt="Python" src="https://img.shields.io/badge/experimentos-Python%203-3776AB?logo=python&logoColor=white">
<img alt="Relatório" src="https://img.shields.io/badge/relat%C3%B3rio-LaTeX%20(AAAI)-008080?logo=latex&logoColor=white">
</p>

<p align="center">
<img src="documentacao/graficos/escala.png" width="720" alt="Tempo por operação da AVL e da hash conforme o número de clientes">
</p>

## Sumário

1. [O problema](#o-problema)
2. [As cinco estruturas](#as-cinco-estruturas)
3. [Custo das operações](#custo-das-operações)
4. [Resultados](#resultados)
5. [Duas decisões de projeto](#duas-decisões-de-projeto)
6. [Rodando](#rodando)
7. [Organização do repositório](#organização-do-repositório)

## O problema

Este TP continua a história do [TP1](https://github.com/gabrielreisz/forja-do-blibblon). Depois de sair da forja, o aventureiro pode procurar a consultoria. Ela cadastra o cliente com a build que ele já tem e calcula o seu poder, que é a soma dos valores dos atributos. A partir daí o sistema precisa responder rápido a três perguntas:

- `BP`: quais clientes têm exatamente um certo poder;
- `BF`: quais têm poder dentro de uma faixa, em ordem de poder e de id;
- `CC`: se duas regiões do mapa estão ligadas por alguma sequência de rotas.

Os clientes também esperam numa fila e são atendidos em lotes, sempre o de maior prioridade primeiro.

```text
E A                          começa com o índice em AVL
A Forca                      cadastra um atributo
C Grunilda 2 0 40 1 35       cadastra cliente com 2 atributos (poder 75)
R Vilarejo                   cadastra uma região
T 0 1 4                      rota entre as regiões 0 e 1, custo 4
```

## As cinco estruturas

```mermaid
flowchart LR
    C[Comandos] --> S[Sistema]
    S --> I{Índice de clientes}
    I -->|modo A| AVL[Árvore AVL<br>chave: poder, id]
    I -->|modo H| H[Tabela hash<br>grupos por poder]
    S --> F[Heap de máximo<br>fila de atendimento]
    S --> M[Mapa<br>listas de adjacência]
    M --> U[Union-find<br>conectividade]
```

O índice troca de estrutura durante a execução com o comando `E`. No modo `A` ele é uma árvore AVL com chave (poder, id). No modo `H` é uma tabela hash por poder, com encadeamento separado, função multiplicativa e fator de carga máximo de 0,75. A fila de atendimento é um heap de máximo. O mapa guarda regiões e rotas em listas de adjacência, e a conectividade é respondida por union-find com união por rank e compressão de caminho.

## Custo das operações

`n` é o número de clientes ativos, `k` o tamanho da resposta, `w` a largura da faixa, `G` o número de poderes distintos e `m` o número de baldes. A coluna da hash é o caso médio.

| Operação | AVL | Hash |
|---|---|---|
| Inserir (`C`) | O(log n) | O(1) amortizado |
| Remover (`D`) | O(log n) | O(1) |
| `BP` | O(log n + k) | O(1 + k) |
| `BF` com w < G | O(log n + k) | O(w + k) |
| `BF` com w ≥ G | O(log n + k) | O(m + g log g + k) |
| Migrar para este modo | O(n log n) | O(n) |

Na fila, inserir e atender custam O(log f). No mapa, `CC` são duas buscas de representante, O(α(V)) amortizado.

## Resultados

Números do [relatório](documentacao/relatorio_aaai.pdf).

| Comparação | Resultado |
|---|---|
| Inserção, remoção e busca exata com 200 mil clientes | hash de 1,8 a 1,9 vez mais rápida |
| Busca por faixa estreita | AVL 1,4 vez mais rápida |
| Busca por faixa larga | AVL 2,4 vezes mais rápida |
| Perfis de carga mistos (30% das consultas são `BF`) | AVL de 3,4 a 3,6 vezes mais rápida no total |
| Memória com poderes variados | hash usou 2,5 vezes mais |
| Conectividade num mapa com 20 mil regiões e 80 mil rotas | union-find em 0,18 µs por consulta, busca em largura em 204 µs |

A hash compensa quando a carga é feita de inserções, remoções e buscas exatas. Basta aparecer busca por faixa com mais de algumas dezenas de poderes de largura e a AVL passa na frente. Migrar 100 mil clientes custa dezenas de milissegundos, então só vale trocar de modo se a carga for mudar por um trecho longo.

<p align="center">
<img src="documentacao/graficos/perfis.png" width="48%" alt="Tempo total por perfil de carga">
<img src="documentacao/graficos/conectividade.png" width="48%" alt="Union-find contra busca em largura">
</p>

## Duas decisões de projeto

### Remoção em O(1) na hash

Na hash, clientes com o mesmo poder formam um grupo com uma lista duplamente encadeada de ids. Cada cliente guarda o endereço do seu nó nessa lista, então a remoção desliga o nó direto, sem procurar. Sem isso, uma entrada em que todos os clientes têm o mesmo poder (todos sem atributos, com poder 0, por exemplo) faria cada remoção percorrer o grupo inteiro, e o custo total ficaria quadrático. O redimensionamento religa os grupos nos baldes novos sem recriar os nós, então os endereços continuam valendo.

### `BF` numa estrutura que não guarda ordem

A busca escolhe a estratégia pela largura `w = b - a` da faixa. Se `w` é menor que o número de poderes distintos, ela testa cada poder de `a` a `b` na tabela e a resposta já sai em ordem. Se não, varre todos os baldes, separa os grupos da faixa e ordena esses grupos por poder com merge sort. Nos dois casos os ids de cada grupo já estão em ordem crescente. A largura é calculada sem sinal para não estourar com faixas enormes.

## Rodando

Precisa de um compilador C++11 (`g++` ou `clang++`) e `make`. Os experimentos usam Python 3 com `pandas` e `matplotlib`.

```sh
git clone https://github.com/gabrielreisz/consultoria-do-blibblon.git
cd consultoria-do-blibblon

make -C TP all
./TP/bin/tp2.out < testes/exemplo.in

sh testes/testar.sh          # exemplo do enunciado e três casos maiores
```

A opção `--bfs` responde `CC` com busca em largura no lugar do union-find, e `--stats` escreve no `stderr` o tempo e os contadores de cada comando. As duas existem só para os experimentos.

<details>
<summary>Refazer os experimentos</summary>

```sh
make -C TP all
cd experimentos
python3 experimentos.py ../TP/bin/tp2.out resultados      # escala, rotatividade, perfis, conectividade
python3 experimentos2.py ../TP/bin/tp2.out resultados     # altura, largura da faixa, poderes distintos, fila
python3 graficos.py resultados ../documentacao/graficos
python3 graficos2.py resultados ../documentacao/graficos
```

</details>

## Organização do repositório

```text
TP/
  Makefile                       make all gera bin/tp2.out
  include/Vetor.h                vetor dinâmico genérico
  src/ArvoreAVL.cpp              modo A do índice
  src/TabelaHash.cpp             modo H do índice
  src/Indice.cpp                 interface única e migração entre os modos
  src/FilaPrioridade.cpp         heap de máximo
  src/Mapa.cpp                   regiões e rotas
  src/ConjuntosDisjuntos.cpp     union-find
  src/Cliente.cpp                atributos, build e poder
  src/Sistema.cpp                um método por comando
  src/main.cpp                   leitura da entrada e opções dos experimentos
testes/                          exemplo do enunciado, três casos maiores e testar.sh
experimentos/                    geradores e scripts dos gráficos; CSVs em resultados/
documentacao/                    relatório (LaTeX e PDF) e gráficos
```

## Sobre a disciplina

Este código foi entregue e avaliado. Se você está cursando Estruturas de Dados, use o repositório para entender as ideias e não copie: os TPs passam por verificação de plágio e por entrevista com o professor. O enunciado não está aqui porque o material é do professor.

Gabriel Reis · Ciência de Dados, UFMG
