#ifndef mochila_h
#define mochila_h
#include <vector>
#include "tipos.h"

using namespace std;

void CadastrarPedido(Pedido &pedido);

void ExibirPedido(const Pedido &pedido);

void AdicionarPedido(
    std::vector<Pedido> &pedidos,
    Pedido pedido
);

struct ResultadoMochila {
    int valorTotal;
    std::vector<Pedido> pedidosSelecionados; // Armazena todos os dados de cada pedido selecionado
};

int MochilaRecursiva( 
    const std::vector<Pedido>& pedidos,
    int capacidade,
    int n
);

ResultadoMochila MochilaProgramacaoDinamica(
    const std::vector<Pedido>& pedidos,
    int capacidade
);

ResultadoMochila MochilaGulosa(
    const std::vector<Pedido>& pedidos,
    int capacidade
);

#endif