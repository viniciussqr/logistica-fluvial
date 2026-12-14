// src/MenuPedidos.cpp
// Submenu do RF5. Cada opcao so chama uma operacao do heap da B e mostra
// o resultado; nenhuma logica de heap fica aqui.
#include "MenuPedidos.h"
#include <iostream>
#include <string>
#include "LeituraArquivos.h"   // lerPedidoLinha: valida o pedido digitado

namespace {

// Mostra um pedido em uma linha. Formato estavel: o teste automatizado
// extrai os ids pelo '#' (ex.: "#102"), entao nao tire o '#'.
void imprimir(const Pedido& p) {
    std::cout << "#" << p.id << " " << p.cliente << " " << p.data
              << " | urgencia " << p.urgencia
              << " | " << p.pesoKg << " kg | R$ " << p.valorFrete << "\n";
}

// Mostra o prompt e le uma linha. Retorna false no fim da entrada (Ctrl+D),
// para o submenu poder encerrar em vez de ficar em laco infinito.
bool lerLinha(const std::string& prompt, std::string& linha) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, linha));
}

// Converte texto em int; rejeita "12abc" (mesma ideia do lerInt do gerador).
bool paraInt(const std::string& s, int& saida) {
    try {
        size_t pos = 0;
        saida = std::stoi(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

// Posicao do pedido com esse id em 'v', ou -1. Complexidade: O(v.size()).
// Linear de proposito: so roda quando o usuario digita algo no menu.
int acharPorId(const std::vector<Pedido>& v, int id) {
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i].id == id) return static_cast<int>(i);
    return -1;
}

// Opcao 1: relatorio completo em ordem de atendimento (heapsort da B).
// Complexidade: O(n log n). Usa uma COPIA da lista, entao a fila nao muda.
void relatorio(const EstadoFila& e) {
    if (e.fila.empty()) { std::cout << "Fila vazia.\n"; return; }
    std::vector<Pedido> ordem = MaxHeapPedidos::gerarRelatorioOrd(e.fila);
    std::cout << "--- Ordem de atendimento (" << ordem.size() << " pedidos) ---\n";
    for (size_t i = 0; i < ordem.size(); ++i) {
        std::cout << (i + 1) << ". ";
        imprimir(ordem[i]);
    }
}

// Opcao 2: mostra o proximo pedido sem remove-lo. O(1).
void consultar(const EstadoFila& e) {
    if (e.heap.vazio()) { std::cout << "Fila vazia.\n"; return; }
    std::cout << "Proximo a atender: ";
    imprimir(e.heap.consultarMax());
}

// Opcao 3: atende (remove) o pedido de maior prioridade. O(log n).
void atender(EstadoFila& e) {
    if (e.heap.vazio()) { std::cout << "Fila vazia.\n"; return; }
    Pedido p = e.heap.extrairMax();
    int pos = acharPorId(e.fila, p.id);       // mantem o espelho em dia
    if (pos >= 0) e.fila.erase(e.fila.begin() + pos);
    std::cout << "Atendido: ";
    imprimir(p);
}

// Opcao 4: altera a urgencia de um pedido que esta na fila. O(log n) no heap.
void alterar(EstadoFila& e) {
    std::string linha;
    int id, urg;
    if (!lerLinha("Id do pedido: ", linha)) return;
    if (!paraInt(linha, id)) { std::cout << "Id invalido\n"; return; }
    if (!lerLinha("Nova urgencia (1-5): ", linha)) return;
    // O heap da B nao valida a faixa da urgencia; a validacao e feita aqui.
    if (!paraInt(linha, urg) || urg < 1 || urg > 5) {
        std::cout << "Urgencia deve ser um inteiro de 1 a 5\n";
        return;
    }
    if (!e.heap.alterarPrioridade(id, urg)) {
        std::cout << "Pedido " << id << " nao esta na fila\n";
        return;
    }
    int pos = acharPorId(e.fila, id);
    if (pos >= 0) e.fila[pos].urgencia = urg;   // espelho
    std::cout << "Urgencia do pedido " << id << " alterada para " << urg << "\n";
}

// Opcao 5: insere um pedido digitado. O(log n) no heap.
void inserir(EstadoFila& e) {
    std::string linha, motivo;
    if (!lerLinha("Pedido (id cliente AAAA-MM-DD peso valor urgencia): ", linha)) return;
    Pedido p;
    if (!lerPedidoLinha(linha, p, motivo)) { std::cout << "Erro: " << motivo << "\n"; return; }
    // Id repetido corromperia o vetor de posicoes do heap, entao e barrado.
    if (acharPorId(e.fila, p.id) >= 0) {
        std::cout << "Erro: ja existe um pedido " << p.id << " na fila\n";
        return;
    }
    e.heap.inserir(p);
    e.fila.push_back(p);
    std::cout << "Pedido " << p.id << " inserido\n";
}

} // namespace

void menuFilaUrgencia(EstadoFila& e, const std::vector<Pedido>& pedidos) {
    // Primeira visita: Constroi-Max-Heap a partir dos pedidos lidos.
    if (!e.iniciada) {
        e.heap.construirMaxHeap(pedidos);
        e.fila = pedidos;
        e.iniciada = true;
    }

    // Invariante do laco: e.fila e e.heap guardam os mesmos pedidos (com as
    // mesmas urgencias). Cada opcao altera os dois juntos.
    std::string linha;
    int opcao = -1;
    while (opcao != 0) {
        std::cout << "\n--- Pedidos por urgencia (" << e.heap.tam() << " na fila) ---\n"
                  << "1) Relatorio em ordem de atendimento\n"
                  << "2) Consultar proximo pedido\n"
                  << "3) Atender proximo pedido\n"
                  << "4) Alterar urgencia de um pedido\n"
                  << "5) Inserir novo pedido\n"
                  << "0) Voltar\n> ";
        if (!std::getline(std::cin, linha)) return;     // fim da entrada
        if (!paraInt(linha, opcao)) { std::cout << "Entrada invalida\n"; opcao = -1; continue; }

        switch (opcao) {
            case 1: relatorio(e); break;
            case 2: consultar(e); break;
            case 3: atender(e);   break;
            case 4: alterar(e);   break;
            case 5: inserir(e);   break;
            case 0: break;
            default: std::cout << "Opcao inexistente\n";
        }
    }
}
