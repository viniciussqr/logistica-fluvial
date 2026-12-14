// src/LeituraArquivos.hpp
// Interface de leitura dos arquivos de entrada (rede.txt e pedidos.txt).
// Contrato com os colegas:
//  - Cada funcao devolve true se o arquivo era valido.
//  - Se devolver false, 'erro' tem uma mensagem clara e a saida fica VAZIA
//    (nunca dados pela metade).
//  - Depois de lerRede, portos[i].id == i, entao o id serve de indice
//    direto na lista de adjacencia do grafo (A).
#ifndef LeituraArquivos_h
#define LeituraArquivos_h

#include <string>
#include <vector>
#include "Tipos.h"

struct DadosRede {
    std::vector<Porto> portos;    // portos[i].id == i (garantido)
    std::vector<Aresta> arestas;  // todas validadas (ids existentes, tipo D/N)
};

bool lerRede(const std::string& caminho, DadosRede& saida, std::string& erro);
bool lerPedidos(const std::string& caminho, std::vector<Pedido>& saida, std::string& erro);
bool lerPedidoLinha(const std::string& linha, Pedido& p, std::string& motivo);
#endif