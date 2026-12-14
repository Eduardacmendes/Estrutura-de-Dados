# Algoritmo A* — Estrutura de Dados I

- **Nome:** Maria Eduarda Cavalcanti Mendes
- **Matrícula:** 20250044477
- **Algoritmo escolhido:** 4. A* (A-estrela)
- **Vídeo:** https://youtu.be/FB5Nm-Bc__4

## Objetivo

Implementar o algoritmo A* em C para encontrar o menor caminho
entre dois pontos de uma grade com obstáculos. O programa informa
o comprimento do caminho, apresenta a rota encontrada e contabiliza
a quantidade de posições exploradas durante a busca.

## Compilação

Para compilar utilizando o Makefile:

```bash
make
```

Também é possível compilar diretamente com GCC:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c astar.c -o astar
```

No Windows, utilizando GCC e PowerShell:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c astar.c -o astar.exe
```

## Execução

Para executar o programa:

```bash
./astar exemplo
```

No Windows:

```powershell
.\astar.exe exemplo
```

Caso nenhum argumento seja informado, o programa executa
o mapa `exemplo`.

### Mapas disponíveis

Os mapas de teste estão definidos no arquivo `main.c`.

| Mapa | Descrição |
| --- | --- |
| exemplo | Grade simples com obstáculos |
| colado | Origem e destino adjacentes |
| labirinto | Grade com diferentes obstáculos |
| parede | Grade com uma barreira horizontal |
| sem_caminho | Grade sem caminho entre a origem e o destino |
| grade_trace | Grade utilizada na apresentação do trabalho |

Para listar os mapas disponíveis:

```bash
./astar --listar
```

Para executar outro mapa:

```bash
./astar labirinto
```

Para executar o exemplo utilizado na apresentação:

```bash
./astar grade_trace
```

## Formato da entrada

O programa também aceita mapas externos em arquivos de texto,
sem necessidade de modificar ou recompilar o código.

A primeira linha deve conter dois números inteiros positivos,
representando a quantidade de linhas e colunas da grade.

Nas linhas seguintes, devem ser informadas as células do mapa.

| Caractere | Significado |
| --- | --- |
| S | Posição inicial |
| G | Destino |
| # | Obstáculo |
| . | Posição livre |

O mapa deve possuir exatamente uma origem e um destino.
Cada linha da grade deve conter a quantidade de caracteres
indicada pelo número de colunas.

Os movimentos permitidos são para cima, para baixo, para a
esquerda e para a direita, todos com custo igual a 1.
Não são permitidos movimentos diagonais.

### Exemplo de entrada externa

Crie um arquivo chamado `meu_mapa.txt` com o seguinte conteúdo:

```text
4 5
S##..
.##.#
.....
####G
```

Salve o arquivo na pasta do projeto e execute:

```bash
./astar meu_mapa.txt
```

No Windows:

```powershell
.\astar.exe meu_mapa.txt
```

### Saída esperada

```text
Comprimento do menor caminho: 7

S##..
*##.#
*****
####G

Posicoes exploradas (A*): 8
```

Os asteriscos representam as posições intermediárias do caminho
encontrado. A origem e o destino são preservados.

A quantidade de posições exploradas corresponde ao número de
nós selecionados durante a busca, incluindo a origem e o destino,
quando alcançado.

Caso não exista um caminho, o programa informa que não há
caminho entre S e G.

## Organização dos arquivos

```text
a_star/
├── astar.c
├── astar.h
├── main.c
├── Makefile
└── README.md
```

- `astar.h`: interface do TAD Mapa.
- `astar.c`: implementação do TAD, leitura, validação e algoritmo A*.
- `main.c`: entrada, saída e mapas de teste.
- `Makefile`: compilação do programa.
- `README.md`: instruções de utilização.

## Sobre a implementação

O mapa foi implementado como um TAD opaco e suas células são
armazenadas em um vetor linear alocado dinamicamente.

Cada célula possui uma estrutura `No`, contendo:

- `g`: menor custo conhecido desde a origem;
- `h`: estimativa do custo até o destino;
- `f`: soma de g e h para os nós descobertos;
- `pai`: índice do predecessor;
- `estado`: novo, aberto ou fechado.

A heurística utilizada é a distância Manhattan.

O conjunto de nós abertos é representado por um vetor de
índices. A cada iteração, o algoritmo percorre esse vetor
procurando o nó com menor f. Em caso de empate, utiliza
o menor h e, posteriormente, o menor índice.

Durante a análise dos vizinhos, caso seja encontrado um caminho
de menor custo, os valores de g, f e pai são atualizados.

Quando o destino é selecionado, o caminho é reconstruído
utilizando os predecessores armazenados durante a busca.

## Complexidade

Considerando V como a quantidade total de células do mapa:

- **Tempo: O(N²)** — limite superior de pior caso, pois o laço
  principal pode selecionar até N nós e, a cada iteração,
  percorre o vetor de abertos, que pode conter até N candidatos.
- **Memória: O(N)** — as estruturas utilizadas crescem
  proporcionalmente à quantidade de células.

## Referências

- Red Blob Games. Introduction to the A* Algorithm.
  https://www.redblobgames.com/pathfinding/a-star/introduction.html

- DataCamp. A* Algorithm: A Complete Guide.
  https://www.datacamp.com/pt/tutorial/a-star-algorithm
