#ifndef mochila_h
#define mochila_h
#include <vector>
#include "Tipos.h"

using namespace std;

struct ResultadoMochila {
    int valorTotal;
    std::vector<Pedido> pedidosSelecionados; // Armazena todos os dados de cada pedido selecionado
};

void CadastrarPedido(std::vector<Pedido>& pedidos);

void ExibirPedido(const Pedido &pedido);

void ListarPedidos(const std::vector<Pedido>& pedidos);

void AdicionarPedido( std::vector<Pedido> &pedidos, Pedido pedido);

ResultadoMochila MochilaRecursiva( const std::vector<Pedido>& pedidos,int capacidade,int n );

ResultadoMochila MochilaProgramacaoDinamica(const std::vector<Pedido>& pedidos, int capacidade);

ResultadoMochila MochilaGulosa( const std::vector<Pedido>& pedidos,int capacidade);

#endif