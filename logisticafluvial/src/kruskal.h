#ifndef kruskal_h
#define kruskal_h

#include <vector>
#include "Tipos.h"
#include "union_find.h"

using namespace std;

//criterios de otimizacao da rede (RF4)
enum class CriterioMST {
    CUSTO, //procura construir uma rede com o menor custo total
    DISTANCIA, //menor distancia total
    TEMPO //menor tempo total
};

struct ResultadoKruskal {
    vector<Aresta> arestasSelecionadas; //armazena todas as conexões escolhidas pelo algoritmo
    long long custoTotal = 0; //armazena a soma dos custos de todas as conexões selecionadas
    long long kmTotal = 0;
    long long horasTotal = 0;
    int numComponentes = 0; //armazena a qtd de componentes conectados que existem depois da execução do algoritmo
    bool conexa = false; //indica se o grafo é conexo, false se existem portos ou grupo de portos sem conexão entre si
};

/*complexidade O(E log E) devido a ordenacao das arestas + O(E * alpha(V)) com union find otimizado
E representa a qtd de arestas 
V representa a qtd de vertices
O(E log E) é o custo de ordenação das arestas, o kruskal precisa organizar as conexões em ordem crescente, considerando o criterio usado*/

ResultadoKruskal executarKruskal(
    int numPortos, //qtd de portos no grafo
    const vector<Aresta>& arestas, //conjunto de conexões disponiveis entre os portos
    CriterioMST criterio = CriterioMST::CUSTO, /*define o criterio usado na otimização, se não informar, o algoritmo busca a arvore
    geradora minina considerando o custo*/
    modoUnionF modoUF = modoUnionF::RANK_PATH_COMPRESS //define a estrategia do union find, RANK_PATH_COMPRESS é o padrão se não for informado
);

#endif