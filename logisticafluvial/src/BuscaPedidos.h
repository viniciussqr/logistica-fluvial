#ifndef BuscaPedidos_h
#define BuscaPedidos_h

#include <vector>
#include <string>
#include "Tipos.h"

// Retorna todos os pedidos registrados na data informada.
std::vector<Pedido> BuscarPedidosPorData(
    std::vector<Pedido> pedidos,
    const std::string& data
);

#endif