# Diário de desenvolvimento

## MARCUS VINÍCIUS BASTOS DE SIQUEIRA
### 24.NOV.2026 (14:35 - 16:00) / (00:00 - 04:45):
    Criação do Grafo.h (interface da classe Grafo com listas de adjacência encadeadas, consulta de vértices/arestas, cálculo de graus, resumo da rede e cópia profunda/gerenciamento de memória - RF1)
### 26.NOV.2026 (14:15 - 15:25) / (22:00 - 05:40):
    Implementação do Grafo.cpp (construção da rede fluvial, cálculo de graus de entrada e saída, exibirResumo(), limpar(), destrutor, construtor de cópia, copiarDe() e operator= - RF1)
### 02.DEZ.2026 (23:50 - 04:00) && 03.DEZ.2026 (00:50 - 04:35):
    Criação e implementação do BFS.h e BFS.cpp (algoritmo de menor caminho por número de trechos/transbordos com fila circular, vetor de predecessores, reconstrução do caminho, exibirResultado() e casos de borda - RF2)
### 06.DEZ.2026 (07:30 - 14:00) / (00:30 - 04:00):
    Criação do DFS.h (estrutura ResultadoDFS, estados de visita NAO_VISITADO, EM_VISITA e VISITADO, e assinaturas de busca recursiva, iterativa, componentes conexos, conectividade e detecção de ciclos dirigidos - RF3)
### 09.DEZ.2026 (22:15 - 05:00):
    Implementação do DFS.cpp (executarRecursiva(), executarIterativa() com pilha explícita, identificação de componentes conexos, conectividade, encontrarCicloDirigido() e exibirResultado() - RF3)
### 14.DEZ.2026 (04:50 / 11:30):
    Validação da suíte de testes de Grafo, BFS e DFS em C++17, organização do histórico de commits na main, configuração de chave SSH e sincronização com o repositório remoto

## JÚLIA COLLIER DOS SANTOS
### 12.DEZ.2026 (10:00 - 20:00) E 13.DEZ.2026 (05:00 - 07:10):
    Criação e desenvolvimento do heap.h e heap.cpp (Max-Heap de pedidos e Heapsort - RF5)
    Criação e execução dos testes unitários do MaxHeapPedidos e Heapsort
### 13.DEZ.2026 (11:35 - 19:40):
    Merge do PR #1 (feature/parte-b-heap) na main
    Criação e desenvolvimento do union_find.h e union_find.cpp (modos INGENUO, RANK e RANK_PATH_COMPRESS - RF4)
    Criação e execução dos testes unitários dos 3 modos do Union-Find
    Merge do PR #2 (feature/parte-b-heap-kruskal) e atualização da estrutura do projeto no README.md
### 13.DEZ.2026 - 14.DEZ.2026 (22:30 - 00:25):
    Criação e desenvolvimento do kruskal.h e kruskal.cpp (árvore/floresta geradora mínima com critérios CUSTO, DISTANCIA e TEMPO - RF4)
    Correção de case-sensitivity do include Tipos.h e validação da integração do Heap com LeituraArquivos.h
    Integração do Kruskal com o MergeSort da equipe (RF7) e merge do PR #5 na main
### 14.DEZ.2026 (09:20 - 11:00):
    Resolução de conflitos e integração do Kruskal (RF4) e do Max-Heap (RF5) ao menu principal em main.cpp
    Criação e execução do teste_integracao_kruskal.cpp com LeituraArquivos.h (critérios CUSTO, DISTANCIA e TEMPO, modos do Union-Find, grafo desconexo e grafo sem arestas)
    Atualização final do diário de bordo e preparação do relatório técnico
    
## VICTORIA YASMIM MIRANDA MACIEL
### 13.DEZ.2026(11:00 - 02:00)
    Criação da Mochila.h
    Criação e desenvolvimento da Mochila.cpp
    Criação da Mergesort.h
    Criação e desenvolvimento da Mergesort.cpp
    Criação da BuscaBinaria.h
    Criação e desenvolvimento da BuscaBinaria.cpp
    + Integração com a main (RF6 e RF7)
    Inicio do desenvolvimento dos testes automatizados

### 14.DEZ.2026(08:50 - 10:10)
    Desenvolvimento dos testes automatizados para Mochila e Busca Binária
    Criação de casos de testes:
     * RF6 - Mochila:
        - pedidos_mochila_guloso.txt
        - todos_cabem.txt
        - nenhum_cabe.txt
        - capacidade_exata.txt
        - melhor_combinacao.txt
        - empate_razao.txt

    * RF7 - Busca Binária:
        - datas_desordenadas.txt
        - todos_mesma_data.txt
        - pedido_unico.txt
        - pedidos_vazio.txt

    Execução e validação dos testes automatizados.
    Todos os testes executados apresentaram resultados esperados.

## AMARILDO DA SILVA CHAGAS JUNIOR
### 12.DEZ.2026 (07:00 - 14:00):
    Criação da Estrutura de pastas
    Criação de Tipos.h
    Criação do Makefile
    Criação do main.cpp
    Criação do gerador.cpp

### 13.DEZ.2026 (20:00 - 06:30 (14.DEZ.2026))
    Após subirem o heap e union_find, foram feitas as seguintes atualizações:
        Atualização de LeituraArquivos.h
        Atualização de LeituraArquivos.cpp
        Criação do MenuPedidos.h
        Criação do MenuPedidos.cpp
        Criação do Benchmark.h
        Criação do Benchmark.cpp
        Atualização do main.cpp
        Atualização do Makefile
        Criação do gerador de gráficos em Python
