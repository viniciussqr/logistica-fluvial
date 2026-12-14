# Diário de desenvolvimento

## Integrante A
## JÚLIA COLLIER DOS SANTOS
### 13.DEZ.2026 (09:00 - 12:30):
    Criação e desenvolvimento do heap.h e heap.cpp (Max-Heap de pedidos - RF5)
    Criação e execução do teste_heap.cpp
    Correção de case-sensitivity do include Tipos.h no heap.h
    Criação e execução do teste_integracao_heap.cpp com LeituraArquivos.h
### 13.DEZ.2026 (14:00 - 18:30):
    Criação e desenvolvimento do union_find.h e union_find.cpp (union-by-rank e path compression - RF4)
    Criação e execução do teste_uf.cpp
### 13.DEZ.2026 (19:00 - 23:55):
    Criação e desenvolvimento do kruskal.h e kruskal.cpp (árvore/floresta geradora mínima - RF4)
    Integração do Kruskal com o MergeSort da equipe (RF7)
    Criação e execução do teste_kruskal.cpp (grafos conexos, desconexos e casos-limite)
    
## VICTORIA YASMIM MIRANDA MACIEL
### 13.DEZ.2026(11:00 - 20:30)
    Criação da Mochila.h
    Criação e desenvolvimento da Mochila.cpp
### 13.DEZ.2026(20:30 - 22:30)
    Criação e desenvolvimento da Ordenação e Busca de pedidos por data

## AMARILDO DA SILVA CHAGAS JUNIOR
### 12.DEZ.2026 (07:00 - 14:00):
    Criação da Estrutura de pastas
    Criação de Tipos.h
    Criação do Makefile
    Criação do main.cpp
    Criação do gerador.cpp
<<<<<<< Updated upstream
=======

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
### 14.DEZ.2026 (09:00 - 12:45):
    Integração dos módulos de Kruskal (RF4), Mochila 0/1 (RF6) e Ordenação/Busca por data (RF7) no main.cpp
    Ajuste de caminhos de inclusão (#include) e compatibilização de assinaturas (MochilaRecursiva, MochilaProgramacaoDinamica, MergeSort e BuscaPedidosPorData)
    Implementação e validação dos experimentos E3 (Mochila Recursiva O(2^n) x PD O(nW)) e E4 (MergeSort O(n lg n) x Insertion Sort O(n^2)) no Benchmark.cpp
    Limpeza de warnings de compilação sob -Wall -Wextra -O2 (tipos size_t e remoção de função auxiliar não utilizada)
    Execução dos benchmarks E1 a E4, geração dos arquivos CSV e plotagem dos gráficos comparativos
