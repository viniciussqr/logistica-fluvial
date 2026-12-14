//
// Created by viniciussqr on 26/11/2026.
//

// src/Grafo.cpp
#include "Grafo.h"

Grafo::Grafo() : totalRotasLidas(0) {}

Grafo::~Grafo() {
    liberarListas();
}

Grafo::Grafo(const Grafo& outro) : totalRotasLidas(0) {
    copiarDe(outro);
}

Grafo& Grafo::operator=(const Grafo& outro) {
    if (this != &outro) {
        liberarListas();
        copiarDe(outro);
    }
    return *this;
}

// Auxiliar: libera todos os nos alocados dinamicamente nas listas de adjacencia.
// Complexidade: Tempo O(n + m), Espaco O(1) extra.
void Grafo::liberarListas() {
    for (NoRota* cabeca : adjacencia) {
        NoRota* atual = cabeca;
        while (atual != nullptr) {
            NoRota* proximoNo = atual->proximo;
            delete atual;
            atual = proximoNo;
        }
    }
    adjacencia.clear();
    grauEntrada.clear();
    grauSaida.clear();
    totalRotasLidas = 0;
}

// Auxiliar: faz copia profunda das listas para evitar compartilhamento de ponteiros.
// Complexidade: Tempo O(n + m), Espaco O(n + m).
void Grafo::copiarDe(const Grafo& outro) {
    portos = outro.portos;
    totalRotasLidas = outro.totalRotasLidas;
    adjacencia.assign(outro.adjacencia.size(), nullptr);
    grauEntrada = outro.grauEntrada;
    grauSaida = outro.grauSaida;

    for (size_t i = 0; i < outro.adjacencia.size(); ++i) {
        const NoRota* origemAtual = outro.adjacencia[i];
        NoRota* caudaLocal = nullptr;
        while (origemAtual != nullptr) {
            NoRota* novo = new NoRota(origemAtual->rota, nullptr);
            if (adjacencia[i] == nullptr) {
                adjacencia[i] = novo;
            } else {
                caudaLocal->proximo = novo;
            }
            caudaLocal = novo;
            origemAtual = origemAtual->proximo;
        }
    }
}

void Grafo::limpar() {
    liberarListas();
    portos.clear();
}

// Auxiliar: traduz o ID do porto para o indice interno (0..n-1).
// Complexidade: Tempo O(n), Espaco O(1).
int Grafo::encontrarIndicePorId(int idPorto) const {
    for (size_t i = 0; i < portos.size(); ++i) {
        if (portos[i].id == idPorto) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Auxiliar: insere um novo no no inicio da lista encadeada do vertice.
// Invariante: os nos antigos continuam acessiveis a partir de 'novoNo->proximo'.
// Complexidade: Tempo O(1), Espaco O(1).
void Grafo::inserirNaCabecaDaLista(int indiceOrigem, const Aresta& rota) {
    NoRota* novoNo = new NoRota(rota, adjacencia[indiceOrigem]);
    adjacencia[indiceOrigem] = novoNo;
}

bool Grafo::adicionarPorto(int id, const std::string& nome) {
    if (encontrarIndicePorId(id) != -1) {
        return false;
    }
    portos.push_back(Porto{id, nome});
    adjacencia.push_back(nullptr);
    grauEntrada.push_back(0);
    grauSaida.push_back(0);
    return true;
}

// Adiciona rota dirigida (dirigida == true) ou nao dirigida (dirigida == false).
// Complexidade: Tempo O(n) pela busca do ID, Espaco O(1) por sentido inserido.
bool Grafo::adicionarRota(int idOrigem, int idDestino, int km, int horas, int custo, bool dirigida) {
    int idxOrigem = encontrarIndicePorId(idOrigem);
    int idxDestino = encontrarIndicePorId(idDestino);

    if (idxOrigem == -1 || idxDestino == -1) {
        return false;
    }

    Aresta ida{idxOrigem, idxDestino, km, horas, custo, dirigida};
    inserirNaCabecaDaLista(idxOrigem, ida);
    grauSaida[idxOrigem]++;
    grauEntrada[idxDestino]++;

    if (!dirigida) {
        Aresta volta{idxDestino, idxOrigem, km, horas, custo, false};
        inserirNaCabecaDaLista(idxDestino, volta);
        grauSaida[idxDestino]++;
        grauEntrada[idxOrigem]++;
    }

    totalRotasLidas++;
    return true;
}

// Preenche o grafo a partir de DadosRede (portos e arestas ja validados na leitura).
// Complexidade: Tempo O(n * m + n), Espaco O(n + m).
void Grafo::construirDaRede(const std::vector<Porto>& listaPortos,
                            const std::vector<Aresta>& listaArestas) {
    limpar();
    portos.reserve(listaPortos.size());
    adjacencia.assign(listaPortos.size(), nullptr);
    grauEntrada.assign(listaPortos.size(), 0);
    grauSaida.assign(listaPortos.size(), 0);

    for (const Porto& p : listaPortos) {
        portos.push_back(p);
    }

    for (const Aresta& r : listaArestas) {
        int idxOrig = (r.origem >= 0 && r.origem < static_cast<int>(portos.size()) &&
                       portos[r.origem].id == r.origem)
                          ? r.origem
                          : encontrarIndicePorId(r.origem);
        int idxDest = (r.destino >= 0 && r.destino < static_cast<int>(portos.size()) &&
                       portos[r.destino].id == r.destino)
                          ? r.destino
                          : encontrarIndicePorId(r.destino);

        if (idxOrig == -1 || idxDest == -1) {
            continue;
        }

        Aresta rotaIda{idxOrig, idxDest, r.km, r.horas, r.custo, r.dirigida};
        inserirNaCabecaDaLista(idxOrig, rotaIda);
        grauSaida[idxOrig]++;
        grauEntrada[idxDest]++;

        if (!r.dirigida) {
            Aresta rotaVolta{idxDest, idxOrig, r.km, r.horas, r.custo, false};
            inserirNaCabecaDaLista(idxDest, rotaVolta);
            grauSaida[idxDest]++;
            grauEntrada[idxOrig]++;
        }

        totalRotasLidas++;
    }
}

int Grafo::quantidadePortos() const {
    return static_cast<int>(portos.size());
}

int Grafo::quantidadeRotas() const {
    return totalRotasLidas;
}

int Grafo::indiceDoPorto(int idPorto) const {
    return encontrarIndicePorId(idPorto);
}

const Porto& Grafo::portoPorIndice(int indice) const {
    return portos.at(static_cast<size_t>(indice));
}

const NoRota* Grafo::listaDeAdjacencia(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(adjacencia.size())) {
        return nullptr;
    }
    return adjacencia[static_cast<size_t>(indice)];
}

int Grafo::obterGrauEntrada(int indice) const {
    return grauEntrada.at(static_cast<size_t>(indice));
}

int Grafo::obterGrauSaida(int indice) const {
    return grauSaida.at(static_cast<size_t>(indice));
}

// Exibe o resumo solicitado no RF1.
// Complexidade: Tempo O(n), Espaco O(1).
void Grafo::exibirResumo(std::ostream& out) const {
    out << "\n--- Resumo da Rede Fluvial (RF1) ---\n";
    out << "Portos (n): " << quantidadePortos()
        << " | Rotas (m): " << quantidadeRotas() << "\n";

    for (int i = 0; i < quantidadePortos(); ++i) {
        out << "Porto [" << portos[i].id << "] " << portos[i].nome
            << " -> Grau de entrada: " << grauEntrada[i]
            << ", Grau de saida: " << grauSaida[i] << "\n";
    }
}
