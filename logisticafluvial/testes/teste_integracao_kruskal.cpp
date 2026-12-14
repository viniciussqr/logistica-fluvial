#include <iostream>
#include <cassert>
#include "../src/LeituraArquivos.h"
#include "../src/kruskal.h"

using namespace std;

int main() {
    DadosRede rede;
    string erro;

    //testa leitura e kruskal com arquivo real, criterio padrao: CUSTO
    assert(lerRede("logisticafluvial/dados/rede.txt", rede, erro));
    assert(!rede.portos.empty()); //verifica se a lista de portos não ta vazia
    assert(!rede.arestas.empty()); // -- conexões

    ResultadoKruskal resCusto = executarKruskal(
        static_cast<int>(rede.portos.size()), //qtd de portos
        rede.arestas, //lista de conexões
        CriterioMST::CUSTO
    );

    /*em qualquer grafo com v vertices, uma floresta/arvore geradora tem no maximo v - 1 arestas
    verificando a qtd de arestas selecionadas*/
    assert(resCusto.arestasSelecionadas.size() <= rede.portos.size() - 1);
    if (resCusto.conexa) { //se todos os portos estiverem conectados
        assert(resCusto.numComponentes == 1); //uma rede deve ter um componente
        assert(resCusto.arestasSelecionadas.size() == rede.portos.size() - 1); //verifica se a qtd de conexões segue o v - 1
    }

    //testa os outros criterios de otimizacao, DISTANCIA e TEMPO
    ResultadoKruskal resDist = executarKruskal(
        static_cast<int>(rede.portos.size()),
        rede.arestas,
        CriterioMST::DISTANCIA
    );
    ResultadoKruskal resTempo = executarKruskal(
        static_cast<int>(rede.portos.size()),
        rede.arestas,
        CriterioMST::TEMPO
    );

    //a arvore com menor custo deve ter custo <= aos outros criterios
    assert(resCusto.custoTotal <= resDist.custoTotal);
    assert(resCusto.custoTotal <= resTempo.custoTotal); 
    assert(resDist.kmTotal <= resCusto.kmTotal); //a árvove por distancia tem que ter distancia total <= a árvore otimizada por custo
    assert(resTempo.horasTotal <= resCusto.horasTotal); //a arvore por tempo tem que ter o tempo total <= a arvore por custo

    //verifica a equivalencia entre os tres modos do union find, mesma MST/custo total
    ResultadoKruskal resIngenuo = executarKruskal(
        static_cast<int>(rede.portos.size()),
        rede.arestas,
        CriterioMST::CUSTO,
        modoUnionF::INGENUO
    );
    ResultadoKruskal resRank = executarKruskal(
        static_cast<int>(rede.portos.size()),
        rede.arestas,
        CriterioMST::CUSTO,
        modoUnionF::RANK //procura manter as arvores dos conjuntos com alturas menores
    );
    assert(resIngenuo.custoTotal == resCusto.custoTotal); //verifica se o md ingenuo encontrou o mesmo custo total
    assert(resRank.custoTotal == resCusto.custoTotal); //verifica se o union by rank encontrou o mesmo custo total
    assert(resIngenuo.numComponentes == resCusto.numComponentes); //verifica se o md ingenuo encontrou a mesma qtd de componentes

    //testa grafo desconexo - como o grafo é desconexo, o resultado deve ser uma floresta e não uma arvore só
    DadosRede redeDesconexa; //armazena uma rede diferente (se tiver) onde nem todos os portos conseguem se conectar
    if (lerRede("logisticafluvial/dados/testes/rede_desconexa.txt", redeDesconexa, erro)) { //se tiver e for lido 
        ResultadoKruskal resDesc = executarKruskal(
            static_cast<int>(redeDesconexa.portos.size()),
            redeDesconexa.arestas,
            CriterioMST::CUSTO
        );
        assert(!resDesc.conexa);
        assert(resDesc.numComponentes > 1); //verifica se existem pelo menos 2 componentes separados
        assert(resDesc.arestasSelecionadas.size() == redeDesconexa.portos.size() - resDesc.numComponentes); //para a floresta, qtd de arestas = qtd de vertices - qtd de componentes conexos
        cout << "Rede desconexa -> Componentes: " << resDesc.numComponentes
             << " | Arestas na floresta: " << resDesc.arestasSelecionadas.size() << endl;
    }

    //testa grafo sem arestas, possui portos mas nenhuma conexão entre eles
    vector<Aresta> semArestas;
    ResultadoKruskal resSemArestas = executarKruskal(4, semArestas, CriterioMST::CUSTO);
    assert(!resSemArestas.conexa); //true já que não tem conexões
    assert(resSemArestas.numComponentes == 4); // 4 portos isolados, então 4 componentes
    assert(resSemArestas.arestasSelecionadas.empty()); //verifica se o vetor de arestas está vazio
    assert(resSemArestas.custoTotal == 0); //custo deve ser 0, já que nenhuma conexão foi selecionada

    cout << "Integracao LeituraArquivos + UnionFind + Kruskal (RF4) ok!" << endl;
    return 0;
}
