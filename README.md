# Seminário de Estruturas de Dados I — Filas em C++

Três implementações genéricas de fila e quatro exercícios resolvidos em C++17. A pasta `include` contém as estruturas, `src/main.cpp` contém os testes e o benchmark, e `src/exercises` contém os programas comentados.

## Compilação e demonstração

Abra esta pasta em uma IDE com CMake ou use o terminal com CMake 3.20+ e um compilador C++17.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\filas_demo.exe --benchmark
.\build\Release\ex02_jogando_cartas.exe
```

Com um gerador de configuração única, como Ninja, os executáveis ficam diretamente em `build`. No Linux, use `./build/ex02_jogando_cartas`. Para a demonstração de cartas, digite `5` e `0` em linhas separadas.

Os testes verificam FIFO, consulta e remoção em fila vazia, inserção em fila cheia, reaproveitamento de posições, expansão com índices fora de ordem e cópia independente dos nós. O benchmark insere e retira 25.000 inteiros por implementação. Os tempos dependem da máquina e do nível de otimização.

Para conferir o uso de memória com GCC ou Clang no Linux ou WSL:

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
cmake --build build-asan
ASAN_OPTIONS=detect_leaks=1 ctest --test-dir build-asan --output-on-failure
```

## Implementações

| Estrutura | Inserção | Remoção | Armazenamento |
| --- | --- | --- | --- |
| [Vetor simples](include/SimpleArrayQueue.hpp) | O(1) | O(n) | Vetor contíguo com capacidade reservada |
| [Vetor circular](include/CircularArrayQueue.hpp) | O(1) fixo ou O(1) amortizado com expansão | O(1) | Vetor contíguo com reaproveitamento de posições |
| [Lista encadeada](include/LinkedQueue.hpp) | O(1) | O(1) | Um nó alocado e um ponteiro para o próximo por elemento |

Nas três filas, `peek`, `isEmpty` e `size` custam O(1). A circular expansível dobra a capacidade e copia os elementos em ordem FIFO em O(n). Nela, `rear` representa a próxima posição de escrita e `back()` consulta o último elemento inserido. Os dois vetores usam o gerenciamento de memória da biblioteca padrão. A fila encadeada implementa a Regra dos Três e libera cada nó com `delete`.

## 1. Número de Chamadas Recentes

Cada chamada chega com um timestamp inteiro em milissegundos, em ordem estritamente crescente. Para cada `t`, conte as chamadas no intervalo inclusivo `[t - 3000, t]`. A fila descarta pela frente os timestamps menores que `t - 3000`. A igualdade permanece dentro da janela.

**Entrada local**

```text
1 100 3001 3002
```

**Saída**

```text
1
2
3
3
```

Cada timestamp entra e sai no máximo uma vez. O custo é O(1) amortizado por chamada, com memória O(w), em que w é o maior número de eventos que ficaram simultaneamente na janela.

[Código comentado](src/exercises/ex01_recent_calls.cpp) · [LeetCode 933](https://leetcode.com/problems/number-of-recent-calls/)

## 2. Jogando Cartas Fora

A fila começa com as cartas de 1 a n. Enquanto houver mais de uma, descarte a primeira e coloque a próxima no fim. Leia um inteiro positivo por caso e encerre ao ler 0. Imprima os descartes em ordem e a carta restante. Com uma única carta, a lista de descartes fica vazia.

**Entrada**

```text
5
1
0
```

**Saída**

```text
Discarded cards: 1, 3, 5, 4
Remaining card: 2
Discarded cards:
Remaining card: 1
```

Há n − 1 rodadas de custo constante. Tempo e memória O(n).

[Código comentado](src/exercises/ex02_jogando_cartas.cpp) · [beecrowd 1110](https://judge.beecrowd.com/en/problems/view/1110)

## 3. Fila Circular de Capacidade Fixa

Inicialize a fila com uma capacidade positiva k. `enQueue` devolve `false` quando a fila está cheia e `deQueue` devolve `false` quando está vazia. `Front` e `Rear` devolvem −1 quando a fila está vazia. Os índices voltam ao início por aritmética modular e o tamanho determina se a fila está cheia.

**Entrada local**

```text
2
enQueue 7
enQueue 8
enQueue 9
deQueue
enQueue 9
Front
Rear
```

**Saída**

```text
true
true
false
true
true
8
9
```

Cada operação custa O(1) e a fila ocupa O(k) posições.

[Código](src/exercises/ex03_circular_queue.cpp) · [Aritmética modular comentada](include/CircularArrayQueue.hpp) · [LeetCode 622](https://leetcode.com/problems/design-circular-queue/)

## 4. Vencedor do Jogo Circular

Numere os jogadores de 1 a n e elimine a k-ésima pessoa contada a cada rodada, contando a primeira posição como 1. A pessoa seguinte inicia a próxima contagem. Leia pares positivos n e k. Na fila, rode os primeiros `(k - 1) % tamanho` jogadores para o fim e retire a nova frente. Quando restar um jogador, devolva seu número.

**Entrada local**

```text
5 2
6 5
```

**Saída**

```text
3
1
```

O tempo é O(n × min(n, k)) como limite superior. A memória é O(n).

[Código comentado](src/exercises/ex04_josephus.cpp) · [LeetCode 1823](https://leetcode.com/problems/find-the-winner-of-the-circular-game/)

Os exemplos marcados como entrada local usam os executáveis do projeto. O LeetCode recebe as classes `RecentCounter`, `MyCircularQueue` e `Solution` por sua própria interface. Em uma submissão, inclua a definição de `CircularArrayQueue` no mesmo arquivo e retire o `main` dos exercícios do LeetCode. No beecrowd, mantenha o `main` e inclua a definição da fila no mesmo arquivo.

## Roteiro da dupla

| Tempo | Responsável | Assunto |
| --- | --- | --- |
| 00:00–04:00 | A | FIFO, operações e limites |
| 04:00–11:00 | B | Vetor simples, volta circular e expansão |
| 11:00–16:30 | A | Nós, ponteiros e remoção do último elemento |
| 16:30–20:00 | B | Custos, compilação e testes |
| 20:00–25:00 | A e B | Simulação de Jogando Cartas Fora, execução e fechamento |

O link da videoaula pode ser incluído aqui após a gravação.
