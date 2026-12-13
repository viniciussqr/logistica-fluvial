// src/main.cpp
// Menu de linha de comando do sistema RioLog.
// Este arquivo so orquestra: le a opcao, valida o estado (rede/pedidos
// carregados) e chama os modulos dos outros integrantes. Nenhum algoritmo
// fica aqui.
#include <iostream>
#include <string>
<<<<<<< HEAD
#include "mochila.h"
=======
#include <vector>
#include "LeituraArquivos.h"
>>>>>>> origin/main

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

<<<<<<< HEAD
static void EmExecucao(const char* nome) {
    std::cout << "[" << nome << "] está sendo implementado\n";
}

int main() {
    std::string linha; // Armazena o texto digitado pelo usuário antes de converter para número
    int opcao = -1;    // Inicializa com -1 para garantir a entrada no laço 'while'
=======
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
>>>>>>> origin/main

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

} // namespace

int main() {
    DadosRede rede;                  // portos + arestas validados
    std::vector<Pedido> pedidos;     // pedidos validados
    bool redeCarregada = false;
    bool pedidosCarregados = false;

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
<<<<<<< HEAD
            case 1: naoImplementado("RF1"); break;
            case 2: naoImplementado("RF2"); break;
            case 3: naoImplementado("RF3"); break;
            case 4: naoImplementado("RF4"); break;
            case 5: naoImplementado("RF5"); break;
            case 6: EmExecucao("RF6"); break;
            case 7: naoImplementado("RF7"); break;
            case 8: naoImplementado("RF8"); break;
            case 0: break;
=======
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
                naoImplementado("RF4");   // TODO: Kruskal do B
                break;
            case 5:
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                naoImplementado("RF5");   // TODO: Heap do B
                break;
            case 6:
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                naoImplementado("RF6");   // TODO: Mochila do C
                break;
            case 7:
                if (!exigirPedidos(pedidosCarregados, pedidos)) break;
                naoImplementado("RF7");   // TODO: Mergesort + busca binaria do C
                break;
            case 8: naoImplementado("RF8"); break;   // TODO: Benchmark (meu)
            case 0: break;                           // sai do laco
>>>>>>> origin/main
            default: std::cout << "Opcao inexistente\n";
        }
    }
    return 0;
}