//
// Created by viniciussqr on 06/12/2026.
//

#ifndef LOGISTICA_FLUVIAL_DFS_H
#define LOGISTICA_FLUVIAL_DFS_H

#pragma once

#include "Grafo.h"
#include <iostream>
#include <vector>

// Estados de visitacao usados na DFS recursiva com cores
enum class CorVertice {
    BRANCO, // Ainda nao visitado
    CINZA,  // Em exploracao (na pilha/caminho ativo)
    PRETO   // Totalmente finalizado
};

struct ResultadoDFS {
    std::vector<int> ordemVisita;                    // Indices visitados na ordem da busca
    std::vector<int> portosAlcancaveis;              // Indices alcancaveis a partir da origem
    std::vector<std::vector<int>> componentesConexos;// Componentes conexos da rede
    bool temCicloDirigido = false;
    std::vector<int> cicloEncontrado;                // Sequencia de indices de um ciclo dirigido
};

class DFS {
private:
    // Pilha LIFO propria (sem std::stack dentro do algoritmo)
    class PilhaPropria {
    private:
        std::vector<int> itens;

    public:
        void empilhar(int valor);
        int desempilhar();
        bool vazia() const;
    };

    // Auxiliares internos
    static std::vector<int> listarVizinhosEmOrdem(const Grafo& grafo, int u);
    static std::vector<int> recortarCiclo(const std::vector<int>& caminhoAtivo, int inicioCiclo);
    static void buscaRecursivaAux(const Grafo& grafo,
                                  int u,
                                  std::vector<CorVertice>& cores,
                                  std::vector<int>& caminhoAtivo,
                                  ResultadoDFS& res,
                                  bool buscarCiclo);

public:
    // DFS recursiva com cores (a partir de idOrigem ou varrendo todos se idOrigem == -1)
    static ResultadoDFS executarRecursiva(const Grafo& grafo, int idOrigem = -1);

    // DFS iterativa com pilha propria (a partir de idOrigem ou varrendo todos se idOrigem == -1)
    static ResultadoDFS executarIterativa(const Grafo& grafo, int idOrigem = -1);

    // Identifica componentes conexos da rede e informa se e conexa
    static std::vector<std::vector<int>> calcularComponentes(const Grafo& grafo, bool& redeConexa);

    // Detecta ciclo dirigido e preenche 'ciclo' com os indices do ciclo
    static bool encontrarCicloDirigido(const Grafo& grafo, std::vector<int>& ciclo);

    // Exibe resumo completo do RF3 comparando recursiva e iterativa
    static void exibirResultado(const Grafo& grafo,
                                int idOrigem,
                                const ResultadoDFS& resRec,
                                const ResultadoDFS& resIter,
                                std::ostream& out = std::cout);
};

#endif //LOGISTICA_FLUVIAL_DFS_H
