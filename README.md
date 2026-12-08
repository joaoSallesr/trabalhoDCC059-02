# Trabalho prático da disciplina de Teoria dos Grafos (DCC059)

## Árvore geradora com mínimo de vértices de ramificação

Um vértice de uma árvore T é de ramificação se tem grau maior que 2 em T. Dado um grafo G = (V, E) conexo e não direcionado, o problema consiste em encontrar uma árvore geradora T de G com o menor número possível de vértices de ramificação:

```math
\min f(T) = |\{ v \in V : \delta_T(v) > 2 \}|
```

## Algoritmos

Os três algoritmos são construtivos: partem do vértice de menor grau e inserem uma aresta por vez, sempre ligando um vértice da árvore a um vértice de fora. Cada aresta candidata `(u, v)` recebe uma classe de prioridade, definida pelo grau de `u` na árvore:

| Classe | Grau de `u` em T | Efeito |
|---|---|---|
| 0 | ≤ 1 | não cria ramificação |
| 1 | ≥ 3 | `u` já é ramificação |
| 2 | = 2 | cria uma nova ramificação |

- **Guloso** (`src/algorithms/greedy.cpp`): escolhe sempre o melhor candidato. Os empates são resolvidos pelo menor grau de `v` em G nas classes 0 e 1, pelo maior número de vizinhos de `u` fora da árvore na classe 2 e, por último, pelos rótulos.
- **Guloso randomizado** (`src/algorithms/randomizedGreedy.cpp`): a cada passo, sorteia a aresta entre os `max(1, ⌈α·c⌉)` primeiros candidatos, onde `c` é o número de candidatos da melhor classe. Repete a construção `--iter` vezes e devolve a melhor árvore.
- **Guloso randomizado reativo** (`src/algorithms/reactiveGreedy.cpp`): sorteia, a cada construção, um α de um conjunto por roleta. A cada bloco de iterações, recalcula as probabilidades com `q_i = ((z* + 1) / (m_i + 1))^δ`, com δ = 50.

Toda solução passa pelo verificador (`src/solution/solutionVerifier.cpp`), que confere o número de arestas, a existência das arestas em G, a conectividade e a aciclicidade (*union-find*) e o número de ramificações. Só as soluções aprovadas são gravadas.

## Estrutura

```
include/, src/
  algorithms/   guloso, randomizado e reativo
  graph/        Node, Edge, Graph e leitura das instâncias
  solution/     Solution e verificador
  utils/        opções de linha de comando, CSV e semente
  main.cpp
instances/
  test/                            instâncias pequenas de teste (test1 a test4)
  Spd_Inst_Rid_Final2/             400 instâncias, 20 a 500 vértices
  Spd_Inst_Rid_Final2_500-1000/    125 instâncias, 600 a 1.000 vértices
experimentos.sh                    execução paralela dos experimentos
COMO_EXECUTAR.txt                  todos os comandos usados no trabalho
```

As instâncias seguem o formato `n m 0` na primeira linha, seguido de uma aresta `u v 0` por linha.

## Compilação

Requer `g++` com suporte a C++17.

Linux:
```
make clean
make all
```

Windows (MinGW):
```
mingw32-make.exe clean
mingw32-make.exe all
```

## Uso

```
./main --instancia <arquivo|pasta> --algoritmo <guloso|randomizado|reativo> [opções]
```

| Opção | Descrição |
|---|---|
| `--instancia <caminho>` | arquivo de instância ou pasta (percorre todos os `.txt`) |
| `--algoritmo <nome>` | `guloso`, `randomizado` ou `reativo` |
| `--alpha <a[,b,...]>` | randomizado: um conjunto de execuções para cada α; reativo: conjunto de α |
| `--iter <n>` | número de construções por execução (randomizado e reativo) |
| `--bloco <n>` | tamanho do bloco de atualização das probabilidades (reativo) |
| `--execucoes <n>` | execuções por instância e α (padrão 1); a execução `r` usa a semente `base + r - 1` |
| `--seed <n>` | semente base (padrão: gerada por data/hora e impressa) |
| `--csv <arquivo>` | arquivo de resultados (padrão `results.csv`) |
| `--solucao` | grava a solução em `solution.txt` (para uma única instância) |
| `--ajuda` | mostra o uso |

Exemplos:
```
./main --instancia instances/test/test3.txt --algoritmo guloso --solucao
./main --instancia instances/test/test3.txt --algoritmo randomizado --alpha 0.05,0.1,0.3 --iter 30 --execucoes 10 --seed 1000
./main --instancia instances/test/test3.txt --algoritmo reativo --alpha 0.05,0.1,0.2,0.3,0.5 --iter 300 --bloco 40 --execucoes 10 --seed 1000
```

## Reproduzindo os experimentos (Linux)

Os parâmetros usados no relatório foram:
- randomizado: α ∈ {0,05; 0,10; 0,30}, 30 construções;
- reativo: α ∈ {0,05; 0,10; 0,20; 0,30; 0,50}, 300 construções, blocos de 40;
- 10 execuções com sementes 1000 a 1009;
- 8 processos em paralelo.

```
./main --instancia instances/Spd_Inst_Rid_Final2 --algoritmo guloso --csv results_guloso.csv
./main --instancia instances/Spd_Inst_Rid_Final2_500-1000 --algoritmo guloso --csv results_guloso.csv
./experimentos.sh randomizado 0.05,0.1,0.3 30 10 1000 8
./experimentos.sh reativo 0.05,0.1,0.2,0.3,0.5 300 10 1000 8
```

O script grava `results_<algoritmo>.csv`, juntando os CSVs parciais de `results/<algoritmo>/`. O tamanho do bloco do reativo pode ser alterado pela variável `BLOCK` (padrão 40).

## Saída

Cada execução acrescenta uma linha ao CSV:

```
data_hora,instancia,algoritmo,alpha,iteracoes,bloco,semente,execucao,tempo_s,ramificacoes,melhor_alpha
```

No reativo, a coluna `alpha` fica vazia e `melhor_alpha` indica o α que gerou a melhor solução. No console, cada instância e α imprime a melhor solução, a média e o tempo médio das execuções.

## Instâncias de teste

| Instância | Vértices | Ótimo |
|---|---|---|
| `test1.txt` | 6 | 0 |
| `test2.txt` | 9 | 1 |
| `test3.txt` | 8 | 2 |
| `test4.txt` | 6 | desconexo (rejeitada) |

## Grupo

- João Salles Rocha
- Mell Feital Rocha
- Letícia Ferreira de Souza Baptista
- Rodrigo Muzzi Cavalieri
