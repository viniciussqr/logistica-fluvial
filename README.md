# RioLog System
## Sistema de linha de comando que planeja a logística da RioLog, empresa fictícia de transporte fluvial no Amazonas.
Projeto final da disciplina Estrutura de Dados Avançada - 3° Período de Ciência da Computação.

---
## Estrutura do Projeto
```text
logistica-fluvial/
├── README.md
└── logisticafluvial/
    ├── Makefile
    ├── DIARIO.md
    ├── criar_testes.sh
    ├── dados/                  # entrada de redes e pedidos
    ├── src/
    │   ├── Tipos.h             # estruturas base: porto, aresta e pedido
    │   ├── LeituraArquivos.*   # carregamento e validação de entradas
    │   ├── gerador.cpp         # gerador de instâncias para benchmarks
    │   ├── heap.h / heap.cpp   # Max Heap de pedidos (RF5) e Heapsort
    │   ├── union_find.*        # estrutura Union Find com 3 modos (RF4 / E2)
    │   ├── kruskal.*           # árvore/floresta Geradora Mínima (RF4)
    │   └── main.cpp            # interface de linha de comando principal
    └── testes/
        ├── teste_heap.cpp      # testes unitários do Max Heap e Heapsort
        ├── teste_uf.cpp        # testes unitários do Union-Find (3 modos)
        ├── teste_kruskal.cpp   # testes unitários do algoritmo Kruskal
        └── testes_automatizados.sh
