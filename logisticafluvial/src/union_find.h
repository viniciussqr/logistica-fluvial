#ifndef union_find_h
#define union_find_h
#include <vector>

using namespace std;

//modos para o E2 (comparação de desempenho do union find)
enum class modoUnionF {
    INGENUO, //O(n) no pior caso, mais simples, sem otimização e compressão de caminho, arvores mais altas (busca mais lenta)
    RANK, //O(log n), tem otimização union by rank, onde o rank representa uma estimativa da altura da arvore
    RANK_PATH_COMPRESS //duas otimizações, union by rank e path compression, onde os elementos encontrados apontam para a raiz
};

class UnionFind {
private:
    vector<int> pai; //cada elemento começa sendo seu proprio pai
    vector<int> rank; //armazena o rank de cada elemento, para controlar a altura estimada das arvores
    modoUnionF modo;

public:
    //usa as duas otimizações por padrão
    UnionFind(int n, modoUnionF modoOp = modoUnionF::RANK_PATH_COMPRESS); //se nenhum modo for informado, utiliza automaticamente a versão com rank e compressão de caminho
    int find(int x); //encontra o representante do conjunto que o elemento pertence
    bool unir(int x, int y); 
    bool conectados(int x, int y); //verifica se dois elementos pertencem ao mesmo conjunto
    
};
#endif
