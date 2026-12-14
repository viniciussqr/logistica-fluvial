//
// Created by viniciussqr on 14/12/2026.
//

// Teste pratico de uso integrado de Grafo.h, BFS.h e DFS.h com Tipos.h.

#include "../src/Tipos.h"
#include "../src/Grafo.h"
#include "../src/BFS.h"
#include "../src/DFS.h"
#include <cassert>
#include <iostream>
#include <vector>

static void testarUsoGrafo(Grafo& grafo) {
    std::cout << "=== 1. Testando Grafo.h (RF1) ===\n";

    // Simula portos e arestas como chegariam de DadosRede (IDs externos nao necessariamente 0..n-1)
    std::vector<Porto> portos = {
        {101, "Porto de Manaus"},
        {102, "Porto de Manacapuru"},
        {103, "Porto de Coari"},
        {104, "Porto de Tefe"},
        {105, "Porto de Itacoatiara"},
        {106, "Porto de Parintins"}
    };

    std::vector<Aresta> arestas = {
        // origem, destino, km, horas, custo, dirigida (true = D, false = N)
        {101, 102, 84, 4, 1200, false},
        {102, 103, 280, 14, 3500, false},
        {103, 104, 160, 9, 2100, false},
        {101, 105, 270, 10, 3000, false},
        {105, 106, 200, 9, 2600, false},
        {104, 103, 160, 7, 1900, true},   // Rota dirigida de volta formando ciclo dirigido
        {101, 106, 420, 18, 5200, false}
    };

    grafo.construirDaRede(portos, arestas);
    grafo.exibirResumo(std::cout);

    // Verifica acesso via ID e indice interno
    int idxManaus = grafo.indiceDoPorto(101);
    int idxTefe = grafo.indiceDoPorto(104);
    assert(idxManaus != -1);
    assert(idxTefe != -1);
    assert(grafo.portoPorIndice(idxManaus).nome == "Porto de Manaus");
    assert(grafo.listaDeAdjacencia(idxManaus) != nullptr);

    // Verifica construtor de copia (copia profunda das listas encadeadas)
    Grafo copiaGrafo(grafo);
    assert(copiaGrafo.quantidadePortos() == grafo.quantidadePortos());
    assert(copiaGrafo.quantidadeRotas() == grafo.quantidadeRotas());
    copiaGrafo.limpar();
    assert(copiaGrafo.quantidadePortos() == 0);
    assert(grafo.quantidadePortos() == 6); // Original intacto
}

static void testarUsoBFS(const Grafo& grafo) {
    std::cout << "\n=== 2. Testando BFS.h (RF2) ===\n";

    // Caso A: Caminho existente (Manaus 101 -> Tefe 104)
    ResultadoBFS resValido = BFS::menorCaminho(grafo, 101, 104);
    assert(resValido.alcancavel);
    assert(resValido.menorTrechos == 3);
    assert(!resValido.caminhoIndices.empty());
    BFS::exibirResultado(grafo, 101, 104, resValido, std::cout);

    // Caso B: Origem igual ao destino (0 trechos)
    ResultadoBFS resMesmoPorto = BFS::menorCaminho(grafo, 101, 101);
    assert(resMesmoPorto.alcancavel);
    assert(resMesmoPorto.menorTrechos == 0);
    BFS::exibirResultado(grafo, 101, 101, resMesmoPorto, std::cout);

    // Caso C: Porto inexistente (ID 999)
    ResultadoBFS resInvalido = BFS::menorCaminho(grafo, 101, 999);
    assert(!resInvalido.alcancavel);
    assert(resInvalido.menorTrechos == -1);
    BFS::exibirResultado(grafo, 101, 999, resInvalido, std::cout);
}

static void testarUsoDFS(const Grafo& grafo) {
    std::cout << "\n=== 3. Testando DFS.h (RF3) ===\n";

    // Executa DFS recursiva e iterativa a partir de Manaus (101)
    ResultadoDFS resRec = DFS::executarRecursiva(grafo, 101);
    ResultadoDFS resIter = DFS::executarIterativa(grafo, 101);

    assert(!resRec.portosAlcancaveis.empty());
    assert(resRec.ordemVisita == resIter.ordemVisita);

    // Verifica componentes conexos e deteccao de ciclo dirigido
    bool conexa = false;
    std::vector<std::vector<int>> comps = DFS::calcularComponentes(grafo, conexa);
    assert(conexa);
    assert(comps.size() == 1);

    std::vector<int> ciclo;
    bool temCiclo = DFS::encontrarCicloDirigido(grafo, ciclo);
    assert(temCiclo);
    assert(!ciclo.empty());

    DFS::exibirResultado(grafo, 101, resRec, resIter, std::cout);
}

int main() {
    Grafo grafo;
    testarUsoGrafo(grafo);
    testarUsoBFS(grafo);
    testarUsoDFS(grafo);

    std::cout << "\n[OK] Todas as verificacoes de uso de Grafo.h, BFS.h e DFS.h passaram!\n";
    return 0;
}
