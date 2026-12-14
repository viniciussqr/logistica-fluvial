//
// Created by viniciussqr on 24/11/2026.
//

#ifndef LOGISTICA_FLUVIAL_GRAFO_H
#define LOGISTICA_FLUVIAL_GRAFO_H

#pragma once

#include "Tipos.h"
#include <iostream>
#include <string>
#include <vector>

// No da lista de adjacencia propria: guarda uma aresta de saida e o proximo no.
struct NoRota {
    Aresta rota;
    NoRota* proximo;

    explicit NoRota(const Aresta& r, NoRota* prox = nullptr)
        : rota(r), proximo(prox) {}
};

// Estrutura central da rede fluvial usando vetor de portos (0..n-1)
// e listas encadeadas de adjacencia para rotas de saida.
class Grafo {
private:
    std::vector<Porto> portos;       // Portos indexados internamente de 0 a n-1
    std::vector<NoRota*> adjacencia; // Cabeca da lista encadeada de cada porto
    std::vector<int> grauEntrada;    // Quantidade de rotas chegando a cada porto
    std::vector<int> grauSaida;      // Quantidade de rotas saindo de cada porto
    int totalRotasLidas;             // Numero total de rotas (m) da rede

    // --- Funcoes auxiliares internas (facilitam leitura e explicacao visual) ---
    int encontrarIndicePorId(int idPorto) const;
    void inserirNaCabecaDaLista(int indiceOrigem, const Aresta& rota);
    void liberarListas();
    void copiarDe(const Grafo& outro);

public:
    Grafo();
    ~Grafo();
    Grafo(const Grafo& outro);
    Grafo& operator=(const Grafo& outro);

    // Constroi/reconstroi o grafo a partir dos vetores validados de DadosRede
    void construirDaRede(const std::vector<Porto>& listaPortos,
                         const std::vector<Aresta>& listaArestas);

    // Cadastro manual util para testes unitarios isolados
    void limpar();
    bool adicionarPorto(int id, const std::string& nome);
    bool adicionarRota(int idOrigem, int idDestino, int km, int horas, int custo, bool dirigida);

    // Consultas em O(1) por indice interno (0..n-1)
    int quantidadePortos() const;
    int quantidadeRotas() const;
    int indiceDoPorto(int idPorto) const;
    const Porto& portoPorIndice(int indice) const;
    const NoRota* listaDeAdjacencia(int indice) const;
    int obterGrauEntrada(int indice) const;
    int obterGrauSaida(int indice) const;

    // Exibe resumo da rede (n, m e graus de entrada/saida por porto - RF1)
    void exibirResumo(std::ostream& out = std::cout) const;
};

#endif //LOGISTICA_FLUVIAL_GRAFO_H
