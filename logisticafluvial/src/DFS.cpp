//
// Created by viniciussqr on 09/12/2026.
//

// src/DFS.cpp
#include "DFS.h"
#include <algorithm>

void DFS::PilhaPropria::empilhar(int valor) {
    itens.push_back(valor);
}

int DFS::PilhaPropria::desempilhar() {
    if (itens.empty()) {
        return -1;
    }
    int topo = itens.back();
    itens.pop_back();
    return topo;
}

bool DFS::PilhaPropria::vazia() const {
    return itens.empty();
}

// Auxiliar: coleta vizinhos de 'u' na ordem em que foram cadastrados na lista.
// Complexidade: Tempo O(grau(u)), Espaco O(grau(u)).
std::vector<int> DFS::listarVizinhosEmOrdem(const Grafo& grafo, int u) {
    std::vector<int> vizinhos;
    const NoRota* atual = grafo.listaDeAdjacencia(u);
    while (atual != nullptr) {
        vizinhos.push_back(atual->rota.destino);
        atual = atual->proximo;
    }
    std::reverse(vizinhos.begin(), vizinhos.end());
    return vizinhos;
}

// Auxiliar: extrai o ciclo a partir do ponto onde uma aresta volta a um vertice CINZA.
// Complexidade: Tempo O(n), Espaco O(n).
std::vector<int> DFS::recortarCiclo(const std::vector<int>& caminhoAtivo, int inicioCiclo) {
    auto pos = std::find(caminhoAtivo.begin(), caminhoAtivo.end(), inicioCiclo);
    if (pos == caminhoAtivo.end()) {
        return {};
    }
    std::vector<int> ciclo(pos, caminhoAtivo.end());
    ciclo.push_back(inicioCiclo);
    return ciclo;
}

// DFS recursiva com cores BRANCO / CINZA / PRETO.
// Invariante do laco: 'caminhoAtivo' contem exatamente os vertices CINZA (em exploracao).
// Complexidade: Tempo O(n + m), Espaco O(n).
void DFS::buscaRecursivaAux(const Grafo& grafo,
                            int u,
                            std::vector<CorVertice>& cores,
                            std::vector<int>& caminhoAtivo,
                            ResultadoDFS& res,
                            bool buscarCiclo) {
    cores[u] = CorVertice::CINZA;
    caminhoAtivo.push_back(u);
    res.ordemVisita.push_back(u);
    res.portosAlcancaveis.push_back(u);

    std::vector<int> vizinhos = listarVizinhosEmOrdem(grafo, u);
    for (int v : vizinhos) {
        if (cores[v] == CorVertice::BRANCO) {
            buscaRecursivaAux(grafo, v, cores, caminhoAtivo, res, buscarCiclo);
        } else if (buscarCiclo && cores[v] == CorVertice::CINZA && !res.temCicloDirigido) {
            res.temCicloDirigido = true;
            res.cicloEncontrado = recortarCiclo(caminhoAtivo, v);
        }
    }

    caminhoAtivo.pop_back();
    cores[u] = CorVertice::PRETO;
}

ResultadoDFS DFS::executarRecursiva(const Grafo& grafo, int idOrigem) {
    ResultadoDFS res;
    int n = grafo.quantidadePortos();
    if (n <= 0) {
        return res;
    }

    std::vector<CorVertice> cores(static_cast<size_t>(n), CorVertice::BRANCO);
    std::vector<int> caminhoAtivo;

    if (idOrigem != -1) {
        int idx = grafo.indiceDoPorto(idOrigem);
        if (idx != -1) {
            buscaRecursivaAux(grafo, idx, cores, caminhoAtivo, res, true);
        }
    } else {
        for (int i = 0; i < n; ++i) {
            if (cores[i] == CorVertice::BRANCO) {
                std::vector<int> comp;
                ResultadoDFS parcial;
                buscaRecursivaAux(grafo, i, cores, caminhoAtivo, parcial, true);
                for (int v : parcial.ordemVisita) {
                    res.ordemVisita.push_back(v);
                    comp.push_back(v);
                }
                if (parcial.temCicloDirigido && !res.temCicloDirigido) {
                    res.temCicloDirigido = true;
                    res.cicloEncontrado = parcial.cicloEncontrado;
                }
                res.componentesConexos.push_back(comp);
            }
        }
    }

    return res;
}

// DFS iterativa usando PilhaPropria.
// Empilha vizinhos na ordem reversa para manter a mesma sequencia de visita da recursiva.
// Complexidade: Tempo O(n + m), Espaco O(n).
ResultadoDFS DFS::executarIterativa(const Grafo& grafo, int idOrigem) {
    ResultadoDFS res;
    int n = grafo.quantidadePortos();
    if (n <= 0) {
        return res;
    }

    std::vector<bool> visitado(static_cast<size_t>(n), false);
    PilhaPropria pilha;

    auto explorarComponente = [&](int inicio, std::vector<int>* compOut) {
        pilha.empilhar(inicio);
        while (!pilha.vazia()) {
            int u = pilha.desempilhar();
            if (visitado[u]) {
                continue;
            }
            visitado[u] = true;
            res.ordemVisita.push_back(u);
            res.portosAlcancaveis.push_back(u);
            if (compOut != nullptr) {
                compOut->push_back(u);
            }

            std::vector<int> vizinhos = listarVizinhosEmOrdem(grafo, u);
            for (auto it = vizinhos.rbegin(); it != vizinhos.rend(); ++it) {
                if (!visitado[*it]) {
                    pilha.empilhar(*it);
                }
            }
        }
    };

    if (idOrigem != -1) {
        int idx = grafo.indiceDoPorto(idOrigem);
        if (idx != -1) {
            explorarComponente(idx, nullptr);
        }
    } else {
        for (int i = 0; i < n; ++i) {
            if (!visitado[i]) {
                std::vector<int> comp;
                explorarComponente(i, &comp);
                res.componentesConexos.push_back(comp);
            }
        }
    }

    return res;
}

std::vector<std::vector<int>> DFS::calcularComponentes(const Grafo& grafo, bool& redeConexa) {
    int n = grafo.quantidadePortos();
    redeConexa = (n > 0);
    if (n <= 0) {
        return {};
    }

    std::vector<bool> visitado(static_cast<size_t>(n), false);
    std::vector<std::vector<int>> componentes;
    PilhaPropria pilha;

    for (int i = 0; i < n; ++i) {
        if (!visitado[i]) {
            std::vector<int> comp;
            pilha.empilhar(i);
            while (!pilha.vazia()) {
                int u = pilha.desempilhar();
                if (visitado[u]) {
                    continue;
                }
                visitado[u] = true;
                comp.push_back(u);

                const NoRota* atual = grafo.listaDeAdjacencia(u);
                while (atual != nullptr) {
                    if (!visitado[atual->rota.destino]) {
                        pilha.empilhar(atual->rota.destino);
                    }
                    atual = atual->proximo;
                }
            }
            componentes.push_back(comp);
        }
    }

    redeConexa = (componentes.size() == 1);
    return componentes;
}

bool DFS::encontrarCicloDirigido(const Grafo& grafo, std::vector<int>& ciclo) {
    ResultadoDFS res = executarRecursiva(grafo, -1);
    ciclo = res.cicloEncontrado;
    return res.temCicloDirigido;
}

void DFS::exibirResultado(const Grafo& grafo,
                          int idOrigem,
                          const ResultadoDFS& resRec,
                          const ResultadoDFS& resIter,
                          std::ostream& out) {
    out << "\n--- Relatorio DFS (RF3) ---\n";

    if (idOrigem != -1) {
        int idx = grafo.indiceDoPorto(idOrigem);
        std::string nome = (idx != -1) ? grafo.portoPorIndice(idx).nome : "Invalido";
        out << "Portos alcancaveis a partir de [" << idOrigem << "] " << nome << ": ";
        for (size_t i = 0; i < resRec.portosAlcancaveis.size(); ++i) {
            out << grafo.portoPorIndice(resRec.portosAlcancaveis[i]).nome;
            if (i + 1 < resRec.portosAlcancaveis.size()) {
                out << ", ";
            }
        }
        out << "\n";
    }

    bool conexa = false;
    auto comps = calcularComponentes(grafo, conexa);
    out << "Rede conexa: " << (conexa ? "Sim" : "Nao")
        << " (Componentes: " << comps.size() << ")\n";
    for (size_t i = 0; i < comps.size(); ++i) {
        out << "  Componente " << (i + 1) << ": ";
        for (size_t j = 0; j < comps[i].size(); ++j) {
            out << grafo.portoPorIndice(comps[i][j]).nome;
            if (j + 1 < comps[i].size()) {
                out << " - ";
            }
        }
        out << "\n";
    }

    std::vector<int> ciclo;
    bool achouCiclo = encontrarCicloDirigido(grafo, ciclo);
    out << "Ciclo dirigido: " << (achouCiclo ? "Sim" : "Nao") << "\n";
    if (achouCiclo && !ciclo.empty()) {
        out << "  Ciclo: ";
        for (size_t i = 0; i < ciclo.size(); ++i) {
            out << grafo.portoPorIndice(ciclo[i]).nome;
            if (i + 1 < ciclo.size()) {
                out << " -> ";
            }
        }
        out << "\n";
    }

    out << "Recursiva == Iterativa: "
        << (resRec.ordemVisita == resIter.ordemVisita ? "Sim" : "Verificar") << "\n";
}
