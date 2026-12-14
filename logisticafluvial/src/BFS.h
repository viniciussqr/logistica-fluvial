//
// Created by viniciussqr on 02/12/2026.
//

#ifndef LOGISTICA_FLUVIAL_BFS_H
#define LOGISTICA_FLUVIAL_BFS_H

// src/BFS.h
#pragma once

#include "Grafo.h"
#include <iostream>
#include <vector>

struct ResultadoBFS {
    bool alcancavel = false;
    int menorTrechos = -1;
    std::vector<int> pred;             // Vetor de predecessores (indices internos)
    std::vector<int> caminhoIndices;   // Caminho reconstruido da origem ao destino
};

class BFS {
private:
    // Fila circular FIFO propria (sem std::queue dentro do algoritmo)
    class FilaCircular {
    private:
        std::vector<int> buffer;
        int cabeca;
        int cauda;
        int qtd;

    public:
        explicit FilaCircular(int capacidade);
        bool vazia() const;
        bool cheia() const;
        bool enfileirar(int valor);
        int desenfileirar();
    };

    // Auxiliar: reconstroi o caminho do destino ate a origem usando o vetor pred[]
    static std::vector<int> reconstruirCaminhoIndices(int idxOrigem,
                                                      int idxDestino,
                                                      const std::vector<int>& pred);

public:
    static ResultadoBFS menorCaminho(const Grafo& grafo, int idOrigem, int idDestino);
    static void exibirResultado(const Grafo& grafo,
                                int idOrigem,
                                int idDestino,
                                const ResultadoBFS& res,
                                std::ostream& out = std::cout);
};

#endif //LOGISTICA_FLUVIAL_BFS_H
