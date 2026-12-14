//
// Created by viniciussqr on 03/12/2026.
//

// src/BFS.cpp
#include "BFS.h"
#include <algorithm>

BFS::FilaCircular::FilaCircular(int capacidade)
    : buffer(capacidade > 0 ? static_cast<size_t>(capacidade) : 1, 0),
      cabeca(0),
      cauda(0),
      qtd(0) {}

bool BFS::FilaCircular::vazia() const {
    return qtd == 0;
}

bool BFS::FilaCircular::cheia() const {
    return qtd == static_cast<int>(buffer.size());
}

bool BFS::FilaCircular::enfileirar(int valor) {
    if (cheia()) {
        return false;
    }
    buffer[cauda] = valor;
    cauda = (cauda + 1) % static_cast<int>(buffer.size());
    qtd++;
    return true;
}

int BFS::FilaCircular::desenfileirar() {
    if (vazia()) {
        return -1;
    }
    int valor = buffer[cabeca];
    cabeca = (cabeca + 1) % static_cast<int>(buffer.size());
    qtd--;
    return valor;
}

// Auxiliar: percorre pred[] a partir do destino ate a origem e inverte o vetor.
// Complexidade: Tempo O(n), Espaco O(n).
std::vector<int> BFS::reconstruirCaminhoIndices(int idxOrigem,
                                                int idxDestino,
                                                const std::vector<int>& pred) {
    std::vector<int> reverso;
    int atual = idxDestino;

    while (atual != -1) {
        reverso.push_back(atual);
        if (atual == idxOrigem) {
            break;
        }
        atual = pred[atual];
    }

    if (reverso.empty() || reverso.back() != idxOrigem) {
        return {};
    }

    std::reverse(reverso.begin(), reverso.end());
    return reverso;
}

// Executa BFS para achar o menor numero de trechos entre dois portos.
// Invariante do laco: os vertices na fila estao em ordem nao decrescente de distancia
// em trechos a partir da origem, e 'pred[v]' aponta para o pai no caminho minimo.
// Complexidade: Tempo O(n + m), Espaco O(n).
ResultadoBFS BFS::menorCaminho(const Grafo& grafo, int idOrigem, int idDestino) {
    ResultadoBFS resultado;
    int n = grafo.quantidadePortos();
    int idxOrigem = grafo.indiceDoPorto(idOrigem);
    int idxDestino = grafo.indiceDoPorto(idDestino);

    if (n <= 0 || idxOrigem == -1 || idxDestino == -1) {
        return resultado;
    }

    std::vector<int> distancia(static_cast<size_t>(n), -1);
    resultado.pred.assign(static_cast<size_t>(n), -1);

    FilaCircular fila(n);
    distancia[idxOrigem] = 0;
    fila.enfileirar(idxOrigem);

    while (!fila.vazia()) {
        int u = fila.desenfileirar();
        if (u == idxDestino) {
            break;
        }

        const NoRota* atual = grafo.listaDeAdjacencia(u);
        while (atual != nullptr) {
            int v = atual->rota.destino;
            if (distancia[v] == -1) {
                distancia[v] = distancia[u] + 1;
                resultado.pred[v] = u;
                fila.enfileirar(v);
            }
            atual = atual->proximo;
        }
    }

    if (distancia[idxDestino] != -1) {
        resultado.alcancavel = true;
        resultado.menorTrechos = distancia[idxDestino];
        resultado.caminhoIndices = reconstruirCaminhoIndices(idxOrigem, idxDestino, resultado.pred);
    }

    return resultado;
}

void BFS::exibirResultado(const Grafo& grafo,
                          int idOrigem,
                          int idDestino,
                          const ResultadoBFS& res,
                          std::ostream& out) {
    int idxOrigem = grafo.indiceDoPorto(idOrigem);
    int idxDestino = grafo.indiceDoPorto(idDestino);

    std::string nomeOrigem = (idxOrigem != -1) ? grafo.portoPorIndice(idxOrigem).nome : "Invalido";
    std::string nomeDestino = (idxDestino != -1) ? grafo.portoPorIndice(idxDestino).nome : "Invalido";

    out << "> Menor numero de transbordos: " << nomeOrigem << " -> " << nomeDestino << "\n";
    if (!res.alcancavel) {
        out << "Nao ha caminho possivel entre " << nomeOrigem << " e " << nomeDestino << ".\n";
        return;
    }

    out << "Trechos: " << res.menorTrechos << "\n";
    out << "Caminho: ";
    for (size_t i = 0; i < res.caminhoIndices.size(); ++i) {
        out << grafo.portoPorIndice(res.caminhoIndices[i]).nome;
        if (i + 1 < res.caminhoIndices.size()) {
            out << " -> ";
        }
    }
    out << "\n";
}
