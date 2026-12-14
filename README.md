# 🚢 RioLog System

Sistema de linha de comando desenvolvido para planejar e gerenciar a logística de uma empresa fictícia de transporte fluvial no Amazonas.

Projeto final da disciplina **Estrutura de Dados Avançada**, do 3º período do curso de Bacharelado em Ciência da Computação.

---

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
