// src/MenuPedidos.h
// Submenu da opcao 5 (RF5): fila de pedidos por urgencia, usando o
// MaxHeapPedidos da Integrante B.
#ifndef MenuPedidos_h
#define MenuPedidos_h

#include <vector>
#include "Tipos.h"
#include "heap.h"

// Estado que PERSISTE entre uma visita e outra ao submenu: se o usuario
// atende um pedido, sai, e volta, o pedido continua atendido.
struct EstadoFila {
    MaxHeapPedidos heap;        // a fila de prioridade em si
    std::vector<Pedido> fila;   // espelho do conteudo do heap (usado no relatorio
    // e para checar ids repetidos). Invariante:
    // mesmos pedidos que o heap, com as mesmas urgencias.
    bool iniciada = false;      // o heap ja foi construido a partir dos pedidos?
};

// Abre o submenu. 'pedidos' e a lista lida do arquivo; so e usada na
// primeira chamada, para construir o heap (Constroi-Max-Heap, O(n)).
// NAO altera 'pedidos' (as opcoes 6 e 7 continuam enxergando a lista completa).
void menuFilaUrgencia(EstadoFila& estado, const std::vector<Pedido>& pedidos);

#endif // MENU_PEDIDOS_H