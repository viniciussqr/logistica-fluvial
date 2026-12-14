# 🚢 RioLog System

Sistema de linha de comando desenvolvido para planejar e gerenciar a logística de uma empresa fictícia de transporte fluvial no Amazonas.

Projeto final da disciplina **Estrutura de Dados Avançada**, do 3º período do curso de Bacharelado em Ciência da Computação.

---
## 🧩 Funcionalidades

O sistema RioLog contempla sete requisitos funcionais (RF1 a RF7), que envolvem a representação e análise de redes fluviais, aplicação de algoritmos de grafos, gerenciamento de pedidos, otimização de cargas e busca de informações.

### RF1 — Representação da rede fluvial

Implementação da estrutura de grafo para representar os portos e as rotas da rede de transporte fluvial.

**Implementações:**
- Estrutura de grafo utilizando listas de adjacência.
- Cadastro e representação de portos e rotas.
- Representação de rotas dirigidas e não dirigidas.
- Armazenamento das informações de distância, tempo e custo das rotas.
- Exibição da quantidade de vértices e arestas.
- Cálculo e exibição dos graus de entrada e saída dos portos.

### RF2 — Busca em largura (BFS)

Implementação do algoritmo Breadth-First Search (BFS) para encontrar o menor número de trechos entre dois portos da rede.

**Implementações:**
- Algoritmo BFS utilizando fila própria.
- Busca do menor número de trechos entre dois portos.
- Utilização do vetor de predecessores (`pred`).
- Reconstrução e exibição do caminho encontrado.
- Tratamento de situações em que não existe caminho entre os portos informados.

### RF3 — Busca em profundidade (DFS)

Implementação do algoritmo Depth-First Search (DFS) para analisar a conectividade e identificar propriedades da rede.

**Implementações:**
- DFS recursiva utilizando coloração dos vértices.
- DFS iterativa utilizando pilha própria.
- Identificação dos portos alcançáveis.
- Identificação dos componentes conexos da rede não dirigida.
- Detecção de ciclos dirigidos e apresentação de um ciclo encontrado.
- Verificação da equivalência dos resultados entre as versões recursiva e iterativa.

### RF4 — Union-Find e algoritmo de Kruskal

Implementação da estrutura Union-Find e do algoritmo de Kruskal para determinar a árvore geradora mínima da rede, considerando os custos das rotas.

**Implementações:**
- Estrutura Union-Find para gerenciamento de conjuntos disjuntos.
- Operações de criação de conjuntos, busca e união.
- Otimização por Union-by-Rank.
- Otimização por Path Compression.
- Implementação do algoritmo de Kruskal.
- Ordenação das arestas utilizando o MergeSort desenvolvido no projeto.
- Seleção das arestas que compõem a árvore geradora mínima.
- Cálculo e apresentação do custo total da rede.
- Identificação de redes desconexas e apresentação da floresta geradora mínima.

### RF5 — Heap e gerenciamento de pedidos

Implementação de uma estrutura Max-Heap para organizar pedidos de acordo com seus níveis de prioridade, permitindo gerenciar a ordem de atendimento.

**Implementações:**
- Max-Heap utilizando vetor.
- Inserção de pedidos na estrutura.
- Extração do elemento de maior prioridade.
- Consulta ao elemento de maior prioridade.
- Alteração da prioridade de um pedido.
- Construção do heap a partir de um vetor.
- Implementação do algoritmo Heapsort.
- Geração de relatório de pedidos em ordem de atendimento.

### RF6 — Problema da mochila 0/1

Implementação de diferentes estratégias para selecionar pedidos considerando o peso, o valor e a capacidade máxima de carga da embarcação, buscando maximizar o valor total transportado.

**Implementações:**
- Solução por recursão ingênua.
- Solução por programação dinâmica.
- Consideração do peso e do valor individual dos pedidos.
- Respeito à capacidade máxima de carga da embarcação.
- Reconstrução dos itens selecionados na solução.
- Apresentação do valor máximo obtido.
- Construção de um contraexemplo para demonstrar que a estratégia gulosa baseada na maior razão valor/peso não garante a solução ótima.

### RF7 — MergeSort e busca binária

Implementação de um algoritmo genérico de ordenação e de busca binária para localizar pedidos registrados em uma determinada data.

**Implementações:**
- MergeSort genérico utilizando templates.
- Utilização de comparadores para permitir diferentes critérios de ordenação.
- Garantia de estabilidade na ordenação.
- Implementação da busca binária por data.
- Localização de todos os pedidos registrados em uma mesma data.
- Disponibilização do MergeSort para reutilização em outros módulos do projeto, incluindo o RF4.

## 💻 Tecnologias e ferramentas

### Linguagens de programação
- **C++:** desenvolvimento dos módulos principais, estruturas de dados e algoritmos do sistema.
- **Python:** geração e análise de gráficos dos experimentos de desempenho.

### Compilador
- **G++ (GNU Compiler Collection):** compilação dos arquivos-fonte em C++.

### Estruturas de dados
- Grafos com listas de adjacência.
- Filas.
- Pilhas.
- Max-Heap.
- Union-Find (Conjuntos Disjuntos).
- Vetores.
- Matrizes.

### Algoritmos
- Busca em Largura (BFS).
- Busca em Profundidade (DFS), recursiva e iterativa.
- Algoritmo de Kruskal.
- MergeSort.
- Busca Binária.
- Heapsort.
- Problema da Mochila 0/1 com recursão e programação dinâmica.

### Ferramentas de desenvolvimento
- **Git:** controle de versão.
- **GitHub:** hospedagem e colaboração no código-fonte.
- **GNU Make:** automatização da compilação.
- **Bash:** criação e execução de scripts de testes automatizados.
- **Visual Studio Code:** ambiente de desenvolvimento.
  
### Sistema operacional utilizado
Ambientes utilizados durante o desenvolvimento, compilação e execução do projeto.
- [Sistema operacional do integrante 1]
- Linux (Zorin OS) - Victoria.
- [Sistema operacional do integrante 3]
- [Sistema operacional do integrante 4]

## 📁 Estrutura do Projeto

O projeto está organizado em diretórios que separam os arquivos de entrada, os módulos da aplicação, os testes automatizados e os resultados dos experimentos.
```text
logisticafluvial/
│
├── dados/
│   ├── pedidos.txt
│   ├── rede.txt
│   ├── teste_1k.txt
│   ├── teste_pedidos_500.txt
│   └── testes/
│       ├── pedidos_empate.txt
│       ├── pedidos_mochila_guloso.txt
│       ├── pedidos_vazio.txt
│       ├── rede_ciclo.txt
│       ├── rede_desconexa.txt
│       ├── rede_porto_isolado.txt
│       ├── rede_sem_ciclo.txt
│       ├── rede_um_porto.txt
│       └── rede_vazia.txt
│
├── resultados/
│   ├── e1_heap.csv
│   ├── e2_unionfind.csv
│   ├── plotar_graficos.py
│   └── graficos/
│       ├── E1_aleatorio_razao.png
│       ├── E1_aleatorio_tempo.png
│       ├── E1_pior_caso_razao.png
│       ├── E1_pior_caso_tempo.png
│       ├── E2_cadeia_razao.png
│       └── E2_cadeia_tempo.png
│
├── src/
│   ├── Benchmark.cpp
│   ├── Benchmark.h
│   ├── BuscaPedidos.cpp
│   ├── BuscaPedidos.h
│   ├── gerador.cpp
│   ├── heap.cpp
│   ├── heap.h
│   ├── kruskal.cpp
│   ├── kruskal.h
│   ├── LeituraArquivos.cpp
│   ├── LeituraArquivos.h
│   ├── main.cpp
│   ├── MenuPedidos.cpp
│   ├── MenuPedidos.h
│   ├── mergesort.h
│   ├── mochila.cpp
│   ├── mochila.h
│   ├── Tipos.h
│   ├── union_find.cpp
│   ├── union_find.h
│
├── testes/
│   ├── teste_heap.cpp
│   ├── teste_integracao_heap.cpp
│   ├── teste_kruskal.cpp
│   ├── teste_uf.cpp
│   └── testes_automatizados.sh
│
├── criar_testes.sh
├── Makefile
├── DIARIO.md
├── .gitignore
├── README.md
└── app
```

### Descrição dos diretórios

| Diretório | Descrição |
|---|---|
| `dados/` | Armazena os arquivos de entrada utilizados pelo sistema e os dados dos experimentos. |
| `dados/testes/` | Contém os arquivos utilizados na validação dos requisitos funcionais. |
| `dados/testes/invalidos/` | Reúne arquivos com dados inválidos para verificar o tratamento de erros. |
| `dados/testes/rf6/` | Armazena os casos de teste relacionados aos algoritmos da mochila. |
| `dados/testes/rf7/` | Armazena os casos de teste relacionados à busca de pedidos por data. |
| `resultados/` | Armazena os resultados dos experimentos e benchmarks, incluindo gráficos e arquivos CSV. |
| `src/` | Contém os arquivos de implementação e cabeçalhos dos módulos do sistema. |
| `testes/` | Reúne os testes unitários, de integração e o script de execução dos testes automatizados. |

### Arquivos principais

- **Makefile:** automatiza o processo de compilação do projeto.
- **DIARIO.md:** registra as atividades e o desenvolvimento realizado pelos integrantes.
- **criar_testes.sh:** gera os arquivos utilizados nos testes automatizados.
- **testes/testes_automatizados.sh:** executa os testes automatizados e apresenta os resultados da validação.
- **README.md:** apresenta informações gerais sobre o projeto, sua estrutura e instruções de utilização.

---

## 🚀 Como executar o projeto

### 1. Pré-requisitos

Antes de executar o RioLog, é necessário ter instalado:

- **Git:** para clonar o repositório.
- **G++:** compilador de C++.
- **GNU Make:** para utilizar as instruções de compilação do Makefile, caso disponível.

Para os experimentos e a geração de gráficos, também é necessário:

- **Python 3:** interpretador utilizado pelo script de geração de gráficos.
- **Bibliotecas Python utilizadas pelo projeto:** necessárias para executar os scripts de análise.

### 2. Clonar o repositório

Abra o terminal e execute:

```bash
git clone https://github.com/viniciussqr/logistica-fluvial.git
```

Entre no diretório do projeto:

```bash
cd logistica-fluvial/logisticafluvial
```

### 3. Compilar o projeto

Na raiz do diretório `logisticafluvial`, execute:

```bash
g++ src/main.cpp \
src/LeituraArquivos.cpp \
src/mochila.cpp \
src/BuscaPedidos.cpp \
src/kruskal.cpp \
src/union_find.cpp \
src/heap.cpp \
src/MenuPedidos.cpp \
src/Benchmark.cpp \
-o app
```

Esse comando compila os módulos da aplicação principal e gera o executável `app`.

**Observação:** o arquivo `src/gerador.cpp` possui uma função `main()` própria e deve ser compilado separadamente, quando necessário.

### 4. Executar o sistema

Após a compilação, execute:

```bash
./app
```

O sistema apresentará o menu principal no terminal, permitindo acessar as funcionalidades implementadas.

### 5. Executar os testes automatizados

Para preparar os arquivos de entrada utilizados nos testes:

```bash
bash criar_testes.sh
```

Em seguida, execute:

```bash
bash testes/testes_automatizados.sh
```

Os resultados serão apresentados diretamente no terminal, indicando os testes aprovados e as possíveis falhas.

## 🧪 Testes automatizados

O projeto possui testes destinados a verificar o funcionamento das estruturas de dados, dos algoritmos e das funcionalidades implementadas.

Os testes são organizados em:

Testes unitários: verificam individualmente estruturas como Heap e Union-Find e algoritmos como Kruskal.

Testes de integração: verificam a interação entre diferentes componentes, como no teste de integração da Heap.

Testes funcionais: verificam o comportamento das funcionalidades do sistema utilizando diferentes arquivos de entrada.

Testes de casos especiais: avaliam situações como arquivos vazios, redes desconexas, portos isolados e empates na seleção de pedidos.

Para preparar os arquivos de teste, execute na raiz do projeto:
```text
bash criar_testes.sh
```
Para executar a suíte automatizada:
```text
bash testes/testes_automatizados.sh
```
O script apresenta no terminal o resultado de cada teste, identificando os casos aprovados e as possíveis falhas.

---
## 🧑‍💻 Equipe do projeto
* Amarildo da Silva Chagas Junior (https://github.com/amarildoschagasjr)
* Julia Collier dos Santos (https://github.com/julia-collier)
* Marcus Vinicius Bastos de Siqueira (https://github.com/viniciussqr)
* Victoria Yasmim Miranda Maciel (https://github.com/ViMirand)
