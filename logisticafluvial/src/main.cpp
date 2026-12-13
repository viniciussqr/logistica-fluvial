#include <iostream>
#include <string>
#include "mochila.h"

// Função auxiliar provisória para exibir um aviso nas funcionalidades ainda não criadas.
// 'static' limita a visibilidade desta função apenas a este arquivo (main.cpp).
static void naoImplementado(const char* nome) {
    std::cout << "[" << nome << "] ainda nao implementado\n";
}

static void EmExecucao(const char* nome) {
    std::cout << "[" << nome << "] está sendo implementado\n";
}

int main() {
    std::string linha; // Armazena o texto digitado pelo usuário antes de converter para número
    int opcao = -1;    // Inicializa com -1 para garantir a entrada no laço 'while'

    // Loop principal do programa: mantém o menu rodando até o usuário escolher 0 (Sair)
    while (opcao != 0) {
        // Exibe as opções do sistema na tela
        std::cout << "\n===================== RioLog =====================\n"
                  << "1) Carregar rede e resumo (RF1)\n"
                  << "2) Menor numero de transbordos - BFS (RF2)\n"
                  << "3) Alcancabilidade, componentes, ciclos - DFS (RF3)\n"
                  << "4) Fibra optica minima - Kruskal (RF4)\n"
                  << "5) Pedidos por urgencia - Heap (RF5)\n"
                  << "6) Carregamento otimo - Mochila (RF6)\n"
                  << "7) Ordenar e buscar pedidos por data (RF7)\n"
                  << "8) Benchmark (RF8)\n"
                  << "0) Sair\n> ";

        // Lê a linha inteira digitada pelo usuário (evita problemas de buffer com 'std::cin >>').
        // Se ocorrer fim de arquivo ou erro de leitura, encerra o loop.
        if (!std::getline(std::cin, linha)) break;

        // Tenta converter o texto lido (string) para um número inteiro (int)
        try {
            opcao = std::stoi(linha);
        }
        // Captura qualquer exceção caso o usuário digite letras, símbolos ou deixe em branco
        catch (...) {
            std::cout << "Entrada invalida\n";
            opcao = -1;
            continue;
        }

        // Direciona a execução conforme o número escolhido no menu
        switch (opcao) {
            case 1: naoImplementado("RF1"); break;
            case 2: naoImplementado("RF2"); break;
            case 3: naoImplementado("RF3"); break;
            case 4: naoImplementado("RF4"); break;
            case 5: naoImplementado("RF5"); break;
            case 6: EmExecucao("RF6"); break;
            case 7: naoImplementado("RF7"); break;
            case 8: naoImplementado("RF8"); break;
            case 0: break;
            default: std::cout << "Opcao inexistente\n";
        }
    }

    return 0;
}