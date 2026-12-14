// src/main.cpp
// Menu de linha de comando do sistema RioLog.
// Este arquivo so orquestra: le a opcao, valida o estado (rede/pedidos
// carregados) e chama os modulos dos outros integrantes. Nenhum algoritmo
// fica aqui.
#include <iostream>
#include <string>
#include <vector>
#include "LeituraArquivos.h"  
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

// Placeholder para opcoes cujo modulo ainda nao foi integrado.
// Trocar pela chamada real quando A, B ou C entregarem a interface.
void naoImplementado(const char* nome) {
    std::cout << "[" << nome << "] ainda nao implementado\n";
}

// Carrega a rede (RF1). Retorna true se o arquivo era valido.
// Se der erro, 'rede' fica vazia (garantia de lerRede) e a mensagem
// de erro e mostrada ao usuario, sem derrubar o programa.
// Complexidade: O(n + m) por causa de lerRede.
bool carregarRede(DadosRede& rede) {
    std::string erro;
    if (!lerRede(pedirCaminho("dados/rede.txt"), rede, erro)) {
        std::cout << "Erro: " << erro << "\n";
        return false;
    }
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

void BuscarPedidosPorData(std::vector<Pedido>& pedidos){
    std::string data;
    std::cout << "Informe a data (AAAA-MM-DD): ";
    std::getline(std::cin, data);
    std::vector<Pedido> encontrados =
        BuscarPedidosPorData(pedidos, data);
    if (encontrados.empty()) {
        std::cout << "Nenhum pedido encontrado para essa data.\n";
    }
    else {
        std::cout << "Pedidos encontrados: "
                << encontrados.size() << "\n";

        for (const Pedido& pedido : encontrados) {
            ExibirPedido(pedido);
        }
    }
}

void exibirResultado(const ResultadoMochila& resultado) {
    cout << "\nResultado da Mochila\n";
    cout << "Valor total: R$ " << resultado.valorTotal << "\n";
    cout << "Pedidos selecionados:\n";

    for (const Pedido& pedido : resultado.pedidosSelecionados) {
        ExibirPedido(pedido);
    }
}

void EscolhasMochila(int escolha, int capacidade, std::vector<Pedido>& pedidos){
    switch(escolha){
        case 1:{
            CadastrarPedido(pedidos);
            break;
        }
        case 2:{
            ResultadoMochila resultado = MochilaGulosa(pedidos, capacidade);
            exibirResultado(resultado);
            break;
        }
        case 3:{
            ResultadoMochila resultado = MochilaRecursiva(pedidos, capacidade, static_cast<int>(pedidos.size()));  
            exibirResultado(resultado); 
            break;
        }
        case 4:{
            ResultadoMochila resultado = MochilaProgramacaoDinamica(pedidos, capacidade);
            exibirResultado(resultado);
            break;
        }
        case 5:{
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
    if (!std::getline(std::cin, linha)) return; //verifica se a leitura falhou ou a entrada foi cancelada, getline permite ler a linha inteira

    CriterioMST criterio = CriterioMST::CUSTO;
    if (linha == "2") criterio = CriterioMST::DISTANCIA;
    else if (linha == "3") criterio = CriterioMST::TEMPO;
    else if (linha != "1") {
        std::cout << "Opcao invalida, usando Custo como padrao.\n";
    }

    ResultadoKruskal res = executarKruskal( //res recebe a execução do kruskal
        static_cast<int>(rede.portos.size()), //obtem a qtd de portos existentes
        rede.arestas, //envia a lista de conexões entre os portos
        criterio //envia o criterio escolhido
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

void executarOpcaoHeap(const std::vector<Pedido>& pedidos) { //recebe um vetor de pedidor por referencia, cada elemento representa um pedido
    MaxHeapPedidos heap;
    heap.construirMaxHeap(pedidos); //transforma os pedidos em uma estrutura max heap

    int sub = -1; //armazena a opção escolhida no menu
    while (sub != 0) {
        std::cout << "\n=== Fila de Urgencia - Max-Heap (RF5) ===\n"
                  << "1 - Consultar pedido mais urgente (O(1))\n"
                  << "2 - Extrair/atender pedido mais urgente (O(log n))\n"
                  << "3 - Alterar urgencia de um pedido (O(log n))\n"
                  << "4 - Exibir relatorio ordenado por urgencia (Heapsort)\n"
                  << "0 - Voltar\n> ";
        std::string linha;
        if (!std::getline(std::cin, linha)) break; //se a leitura falhar, break
        try { sub = std::stoi(linha); } //converte string para int
        catch (...) { 
            std::cout << "Entrada invalida!\n"; 
            continue; 
        }

        if (sub == 1) {
            if (heap.vazio()) { 
                std::cout << "Heap vazio\n"; 
                continue; 
            }
            ExibirPedido(heap.consultarMax());
        } else if (sub == 2) {
            if (heap.vazio()) { 
                std::cout << "Heap vazio\n"; 
                continue; 
            }
            std::cout << "Pedido atendido:\n";
            ExibirPedido(heap.extrairMax()); //remove o pedido mais urgente (reorganiza a estrutura)
        } else if (sub == 3) {
            if (heap.vazio()) { 
                std::cout << "Heap vazio\n"; 
                continue; 
            }
            std::cout << "ID do pedido: ";
            std::string sId;
            if (!std::getline(std::cin, sId)) break;
            std::cout << "Nova urgencia: ";
            std::string sUrg;
            if (!std::getline(std::cin, sUrg)) break;
            try {
                int id = std::stoi(sId); //conversão de string para int
                int novaUrg = std::stoi(sUrg);
                if (heap.alterarPrioridade(id, novaUrg)) {
                    std::cout << "Prioridade atualizada com sucesso\n";
                } else {
                    std::cout << "Pedido nao encontrado no heap\n";
                }
            } catch (...) {
                std::cout << "Valores invalidos\n";
            }
        } else if (sub == 4) {
            std::vector<Pedido> ordenados = MaxHeapPedidos::gerarRelatorioOrd(pedidos);
            std::cout << "Total de pedidos ordenados: " << ordenados.size() << "\n";
            for (const Pedido& p : ordenados) {
                ExibirPedido(p);
            }
        } else if (sub != 0) {
            std::cout << "Opcao invalida!\n";
        }
    }
}
} // namespace

int main() {
    DadosRede rede;                  // portos + arestas validados
    std::vector<Pedido> pedidos;     // pedidos validados
    bool redeCarregada = false;
    bool pedidosCarregados = false;
    EstadoFila filaUrgencia;         // heap + espelho; persiste entre visitas a opcao 5

    std::string linha;
    int opcao = -1;

    // Invariante do laco: a cada inicio de iteracao,
    //  (1) redeCarregada == true  <=>  'rede' guarda dados validos da ultima
    //      carga bem-sucedida (uma carga falha zera a flag e esvazia 'rede');
    //  (2) pedidosCarregados == true  <=>  'pedidos' guarda dados validos;
    //  (3) opcao != 0, ou seja, o usuario ainda nao pediu para sair.
    // Termina quando o usuario digita 0 ou a entrada acaba (EOF / Ctrl+D).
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

        // getline + stoi em vez de 'cin >> int': se o usuario digitar letra,
        // cin entraria em estado de falha e o laco ficaria infinito.
        if (!std::getline(std::cin, linha)) break;   // EOF
        try { opcao = std::stoi(linha); }
        catch (...) { std::cout << "Entrada invalida\n"; opcao = -1; continue; }

        switch (opcao) {
            case 1:
                // Se a nova carga falhar, a flag volta a false (rede esta vazia).
                redeCarregada = carregarRede(rede);
                // TODO: chamar o resumo do A (graus de entrada/saida)
                break;
            case 2:
                if (!exigirRede(redeCarregada)) break;
                naoImplementado("RF2");   // TODO: BFS do A
                break;
            case 3:
                if (!exigirRede(redeCarregada)) break;
                naoImplementado("RF3");   // TODO: DFS do A
                break;
            case 4:
                if (!exigirRede(redeCarregada)) break;
                executarOpcaoKruskal(rede);   // TODO: Kruskal do B
                break;
            case 5:
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                menuFilaUrgencia(filaUrgencia, pedidos);   // RF5
                break;
            case 6:{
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
                }
                catch (...) {
                    std::cout << "Capacidade invalida!\n";
                    break;
                }
                std::cout<<"Há 5 formas de visualizar a escolha de pedidos e fazer o uso da mochila."<<endl;
                std::cout<<"1- Adicionar pedido."<<endl;
                std::cout<<"2- Mochila Gulosa (Escolha da melhor configuração de pedidos de forma gulosa)"<<endl;
                std::cout<<"3- Mochila Recursiva (Escolha da melhor configuração de forma ingênua.)"<<endl;
                std::cout<<"4- Mochila Dinâmica (Procura da melhor configuração da mochila com programação dinâmica.)"<<endl;
                std::cout<<"5- Listar TODOS OS PEDIDOS, não somente os que cabem na mochila."<<endl;
                std::cout<<"Escolha uma delas: ";
                std::string linhaEscolha;
                if (!std::getline(std::cin, linhaEscolha)) break;
                int escolha;
                try {
                    escolha = std::stoi(linhaEscolha);
                }
                catch (...) {
                    std::cout << "Entrada invalida!\n";
                    break;
                }
                EscolhasMochila(escolha, capacidade, pedidos);
                break;
            }
            case 7:{
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                BuscarPedidosPorData(pedidos);
                break;
            }
            case 8: 
                menuBenchmark(); 
                break;   // TODO: Benchmark (meu)
            case 0: 
                break;
            default: 
                std::cout << "Opcao inexistente\n";
        }
    }
    return 0;
}