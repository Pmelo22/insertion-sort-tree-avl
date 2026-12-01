# Insertion Sort x Tree Sort com AVL

Trabalho de Estrutura de Dados Básica (Engenharia de Computação, UEMA), Prof. Wesley Dominices.

Alunos: Patrick Melo Albuquerque e Ana Beatriz Silva Santos.

Comparamos o tempo do Insertion Sort com o Tree Sort usando árvore AVL em 10 arquivos de 50 mil a 500 mil números.
O tempo de cada ordenação foi medido com `clock()` e os gráficos foram feitos em Python.

## Estrutura

```
InsertionTreeAVL/
    InsertionTreeAVL.cbp   projeto do Code::Blocks
    main.c                 Insertion Sort, AVL, Tree Sort e medição de tempo
    dados/                 dados_1.txt ... dados_10.txt
    resultados.txt         n, tempo do Insertion e tempo do Tree Sort
graficos/
    plot.py                gera os gráficos a partir do resultados.txt
    *.png                  gráficos gerados
relatorio/
    relatorio.pdf
apresentacao/
    Slides-InsertionSort-TreeSortAVL.pdf
```

## Como rodar

**Code::Blocks:** abrir `InsertionTreeAVL/InsertionTreeAVL.cbp`, escolher o alvo Release e apertar F9.

**Terminal (Linux ou Mac):**

```
cd InsertionTreeAVL
gcc -O2 -std=c99 main.c -o InsertionTreeAVL
./InsertionTreeAVL
```

No menu, a opção 1 roda os 10 arquivos e grava o `resultados.txt` (cerca de 1 minuto). A opção 2 roda um arquivo só.
O programa tem que ser executado de dentro da pasta `InsertionTreeAVL`, porque lê os dados de `dados/`.

**Gráficos:**

```
pip install matplotlib
cd graficos
python plot.py
```

## Resultados

Medidos num MacBook Air M4 com Clang `-O2`.

| n | Insertion Sort (s) | Tree Sort AVL (s) |
|---:|---:|---:|
| 50.000 | 0,154 | 0,008 |
| 100.000 | 0,593 | 0,012 |
| 150.000 | 1,374 | 0,019 |
| 200.000 | 2,475 | 0,028 |
| 250.000 | 3,826 | 0,034 |
| 300.000 | 5,552 | 0,041 |
| 350.000 | 7,538 | 0,050 |
| 400.000 | 9,864 | 0,060 |
| 450.000 | 12,502 | 0,069 |
| 500.000 | 15,423 | 0,078 |

O Insertion Sort é O(n²) no caso médio: quando n dobra, o tempo fica cerca de 4 vezes maior.
O Tree Sort com AVL é O(n log n) em qualquer caso, porque a árvore se mantém balanceada.
Com 500 mil números o Tree Sort foi cerca de 197 vezes mais rápido.
