// src/main.cpp
// Menu de linha de comando do sistema RioLog.
// Este arquivo so orquestra: le a opcao, valida o estado (rede/pedidos
// carregados) e chama os modulos dos outros integrantes. Nenhum algoritmo
// fica aqui.
#include <iostream>
#include <string>
#include <vector>
#include "LeituraArquivos.h"
#include "Grafo.h"
#include "BFS.h"
#include "DFS.h"
#include "mochila.h"
#include "BuscaPedidos.h"
#include "heap.h"
#include "kruskal.h"
#include "MenuPedidos.h"   // RF5: submenu da fila por urgencia (heap da B)
#include "Benchmark.h"     // RF8: experimentos E1 a E4

namespace {  // funcoes visiveis somente neste arquivo

// Pergunta um caminho ao usuario. Enter vazio = usa o caminho padrao.
// Complexidade: O(L), L = tamanho do texto digitado.
std::string pedirCaminho(const std::string& padrao) {
    std::cout << "Arquivo [" << padrao << "]: ";
    std::string c;
    std::getline(std::cin, c);
    return c.empty() ? padrao : c;
}

// Carrega a rede (RF1) e constroi o grafo. Retorna true se o arquivo era valido.
// Se der erro, 'rede' e 'grafo' ficam vazios e a mensagem de erro e exibida.
// Complexidade: O(n + m).
bool carregarRede(DadosRede& rede, Grafo& grafo) {
    std::string erro;
    if (!lerRede(pedirCaminho("dados/rede.txt"), rede, erro)) {
        grafo.limpar();
        std::cout << "Erro: " << erro << "\n";
        return false;
    }
    grafo.construirDaRede(rede.portos, rede.arestas);
    std::cout << "OK: " << rede.portos.size() << " portos, "
              << rede.arestas.size() << " rotas\n";
    return true;
}

// Carrega a lista de pedidos. Mesma ideia de carregarRede.
// Complexidade: O(k), k = numero de pedidos.
bool carregarPedidos(std::vector<Pedido>& pedidos) {
    std::string erro;
    if (!lerPedidos(pedirCaminho("dados/pedidos.txt"), pedidos, erro)) {
        std::cout << "Erro: " << erro << "\n";
        return false;
    }
    std::cout << "OK: " << pedidos.size() << " pedidos\n";
    return true;
}

// Guarda das opcoes 2, 3 e 4: so deixa seguir se a rede ja foi carregada.
bool exigirRede(bool carregada) {
    if (!carregada) std::cout << "Carregue a rede primeiro (opcao 1)\n";
    return carregada;
}

// Guarda das opcoes 5, 6 e 7: carrega os pedidos na primeira vez que forem
// necessarios. 'carregados' e passado por referencia para a flag persistir
// entre as chamadas (nao precisa recarregar a cada opcao).
bool exigirPedidos(bool& carregados, std::vector<Pedido>& pedidos) {
    if (!carregados) carregados = carregarPedidos(pedidos);
    return carregados;
}

void executarOpcaoBFS(const Grafo& grafo) {
    std::string sOrig, sDest;
    std::cout << "ID do porto de origem: ";
    if (!std::getline(std::cin, sOrig)) return;
    std::cout << "ID do porto de destino: ";
    if (!std::getline(std::cin, sDest)) return;

    try {
        int idOrigem = std::stoi(sOrig);
        int idDestino = std::stoi(sDest);
        ResultadoBFS res = BFS::menorCaminho(grafo, idOrigem, idDestino);
        BFS::exibirResultado(grafo, idOrigem, idDestino, res);
    } catch (...) {
        std::cout << "IDs invalidos!\n";
    }
}

void executarOpcaoDFS(const Grafo& grafo) {
    std::string sOrig;
    std::cout << "ID do porto de origem (-1 para varrer toda a rede): ";
    if (!std::getline(std::cin, sOrig)) return;

    try {
        int idOrigem = sOrig.empty() ? -1 : std::stoi(sOrig);
        ResultadoDFS resRec = DFS::executarRecursiva(grafo, idOrigem);
        ResultadoDFS resIter = DFS::executarIterativa(grafo, idOrigem);
        DFS::exibirResultado(grafo, idOrigem, resRec, resIter);
    } catch (...) {
        std::cout << "ID invalido!\n";
    }
}

void executarBuscaPorData(std::vector<Pedido>& pedidos) {
    std::string data;
    std::cout << "Informe a data (AAAA-MM-DD): ";
    std::getline(std::cin, data);
    std::vector<Pedido> encontrados = ::BuscarPedidosPorData(pedidos, data);
    if (encontrados.empty()) {
        std::cout << "Nenhum pedido encontrado para essa data.\n";
    } else {
        std::cout << "Pedidos encontrados: " << encontrados.size() << "\n";
        for (const Pedido& pedido : encontrados) {
            ExibirPedido(pedido);
        }
    }
}

void exibirResultadoMochila(const ResultadoMochila& resultado) {
    std::cout << "\nResultado da Mochila\n";
    std::cout << "Valor total: R$ " << resultado.valorTotal << "\n";
    std::cout << "Pedidos selecionados:\n";

    for (const Pedido& pedido : resultado.pedidosSelecionados) {
        ExibirPedido(pedido);
    }
}

void EscolhasMochila(int escolha, int capacidade, std::vector<Pedido>& pedidos) {
    switch (escolha) {
        case 1: {
            CadastrarPedido(pedidos);
            break;
        }
        case 2: {
            ResultadoMochila resultado = MochilaGulosa(pedidos, capacidade);
            exibirResultadoMochila(resultado);
            break;
        }
        case 3: {
            ResultadoMochila resultado = MochilaRecursiva(pedidos, capacidade, static_cast<int>(pedidos.size()));
            exibirResultadoMochila(resultado);
            break;
        }
        case 4: {
            ResultadoMochila resultado = MochilaProgramacaoDinamica(pedidos, capacidade);
            exibirResultadoMochila(resultado);
            break;
        }
        case 5: {
            ListarPedidos(pedidos);
            break;
        }
        default: {
            std::cout << "Escolha invalida!\n";
            break;
        }
    }
}

void executarOpcaoKruskal(const DadosRede& rede) {
    std::cout << "\nCriterio de otimizacao:\n"
              << "1 - Menor Custo\n"
              << "2 - Menor Distancia (km)\n"
              << "3 - Menor Tempo (horas)\n"
              << "Escolha: ";
    std::string linha;
    if (!std::getline(std::cin, linha)) return;

    CriterioMST criterio = CriterioMST::CUSTO;
    if (linha == "2") criterio = CriterioMST::DISTANCIA;
    else if (linha == "3") criterio = CriterioMST::TEMPO;
    else if (linha != "1") {
        std::cout << "Opcao invalida, usando Custo como padrao.\n";
    }

    ResultadoKruskal res = executarKruskal(
        static_cast<int>(rede.portos.size()),
        rede.arestas,
        criterio
    );

    std::cout << "\n=== Resultado Kruskal (RF4) ===\n"
              << "Rede conexa: " << (res.conexa ? "Sim" : "Nao") << "\n"
              << "Componentes conexas: " << res.numComponentes << "\n"
              << "Conexoes selecionadas: " << res.arestasSelecionadas.size() << "\n"
              << "Custo total: " << res.custoTotal << "\n"
              << "Distancia total: " << res.kmTotal << " km\n"
              << "Tempo total: " << res.horasTotal << " h\n";

    for (const Aresta& a : res.arestasSelecionadas) {
        std::cout << "  Porto " << a.origem << " <-> Porto " << a.destino
                  << " | Custo: " << a.custo
                  << " | Km: " << a.km
                  << " | Horas: " << a.horas << "\n";
    }
}

} // namespace

int main() {
    DadosRede rede;                  // portos + arestas validados
    Grafo grafo;                     // representacao em lista de adjacencia (RF1-RF3)
    std::vector<Pedido> pedidos;     // pedidos validados
    bool redeCarregada = false;
    bool pedidosCarregados = false;
    EstadoFila filaUrgencia;         // heap + espelho; persiste entre visitas a opcao 5

    std::string linha;
    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n=== RioLog ===\n"
                  << "1) Carregar rede e resumo (RF1)\n"
                  << "2) Menor numero de transbordos - BFS (RF2)\n"
                  << "3) Alcancabilidade, componentes, ciclos - DFS (RF3)\n"
                  << "4) Fibra optica minima - Kruskal (RF4)\n"
                  << "5) Pedidos por urgencia - Heap (RF5)\n"
                  << "6) Carregamento otimo - Mochila (RF6)\n"
                  << "7) Ordenar e buscar pedidos por data (RF7)\n"
                  << "8) Benchmark (RF8)\n"
                  << "0) Sair\n> ";

        if (!std::getline(std::cin, linha)) break;   // EOF
        try { opcao = std::stoi(linha); }
        catch (...) { std::cout << "Entrada invalida\n"; opcao = -1; continue; }

        switch (opcao) {
            case 1:
                redeCarregada = carregarRede(rede, grafo);
                if (redeCarregada) {
                    grafo.exibirResumo();   // RF1
                }
                break;
            case 2:
                if (!exigirRede(redeCarregada)) break;
                executarOpcaoBFS(grafo);   // RF2
                break;
            case 3:
                if (!exigirRede(redeCarregada)) break;
                executarOpcaoDFS(grafo);   // RF3
                break;
            case 4:
                if (!exigirRede(redeCarregada)) break;
                executarOpcaoKruskal(rede);   // RF4
                break;
            case 5:
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                menuFilaUrgencia(filaUrgencia, pedidos);   // RF5
                break;
            case 6: {
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                std::cout << "Informe a capacidade da mochila (em kg): ";
                std::string linhaCapacidade;
                if (!std::getline(std::cin, linhaCapacidade)) break;
                int capacidade;
                try {
                    capacidade = std::stoi(linhaCapacidade);
                    if (capacidade <= 0) {
                        std::cout << "A capacidade deve ser maior que zero.\n";
                        break;
                    }
                } catch (...) {
                    std::cout << "Capacidade invalida!\n";
                    break;
                }
                std::cout << "Ha 5 formas de visualizar a escolha de pedidos e fazer o uso da mochila.\n"
                          << "1- Adicionar pedido.\n"
                          << "2- Mochila Gulosa (Escolha da melhor configuracao de pedidos de forma gulosa)\n"
                          << "3- Mochila Recursiva (Escolha da melhor configuracao de forma ingenua)\n"
                          << "4- Mochila Dinamica (Procura da melhor configuracao da mochila com programacao dinamica)\n"
                          << "5- Listar TODOS OS PEDIDOS, nao somente os que cabem na mochila.\n"
                          << "Escolha uma delas: ";
                std::string linhaEscolha;
                if (!std::getline(std::cin, linhaEscolha)) break;
                int escolha;
                try {
                    escolha = std::stoi(linhaEscolha);
                } catch (...) {
                    std::cout << "Entrada invalida!\n";
                    break;
                }
                EscolhasMochila(escolha, capacidade, pedidos);
                break;
            }
            case 7: {
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                executarBuscaPorData(pedidos);
                break;
            }
            case 8:
                menuBenchmark();
                break;
            case 0:
                break;
            default:
                std::cout << "Opcao inexistente\n";
        }
    }
    return 0;
}