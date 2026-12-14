#include <iostream>
#include "BuscaPedidos.h"
#include "mergesort.h"

// Compara dois pedidos pela data.
static bool CompararData(const Pedido& a, const Pedido& b) {
    return a.data < b.data;
}

static int BuscaBinaria(
    const std::vector<Pedido>& pedidos,
    const std::string& data
) {
    int inicio = 0;
    int fim = static_cast<int>(pedidos.size()) - 1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (pedidos[meio].data == data) {
            return meio;
        }

        if (pedidos[meio].data < data) {
            inicio = meio + 1;
        }
        else {
            fim = meio - 1;
        }
    }

    return -1;
}

std::vector<Pedido> BuscarPedidosPorData(
    std::vector<Pedido> pedidos,
    const std::string& data
) {
    // Ordena os pedidos pela data
    MergeSort(pedidos, CompararData);

    // Procura uma ocorrência da data
    int indice = BuscaBinaria(pedidos, data);

    std::vector<Pedido> resultado;

    // Se não encontrou a data, retorna vetor vazio
    if (indice == -1) {
        return resultado;
    }

    // Define os limites iniciais
    int inicioOcorrencias = indice;
    int fimOcorrencias = indice;

    // Volta para encontrar a primeira ocorrência
    while (inicioOcorrencias > 0 &&
           pedidos[inicioOcorrencias - 1].data == data) {
        inicioOcorrencias--;
    }

    // Avança para encontrar a última ocorrência
    while (fimOcorrencias < static_cast<int>(pedidos.size()) - 1 &&
           pedidos[fimOcorrencias + 1].data == data) {
        fimOcorrencias++;
    }

    // Armazena todas as ocorrências
    for (int i = inicioOcorrencias; i <= fimOcorrencias; i++) {
        resultado.push_back(pedidos[i]);
    }

    return resultado;
}