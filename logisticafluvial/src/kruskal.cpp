#include "kruskal.h"
#include "mergesort.h"

//determina qual atributo da aresta vai ser considerado como peso
static int obterPeso(const Aresta& a, CriterioMST criterio) {
    if (criterio == CriterioMST::CUSTO) return a.custo; //se o criterio for custo, a func retorna o valor financeiro da conexão
    if (criterio == CriterioMST::DISTANCIA) return a.km;
    return a.horas; //CriterioMST::TEMPO
}

ResultadoKruskal executarKruskal(
    int numPortos,
    const vector<Aresta>& arestas, //lista de conexões entre os portos
    CriterioMST criterio,
    modoUnionF modoUF
) {
    ResultadoKruskal res;
    //verificar se a qtd de portos é menor ou igual a 0
    if (numPortos <= 0) {
        res.numComponentes = 0; //define que existem 0 componentes
        res.conexa = true; //define que o resultado é considerado conexo nesse caso 
        return res;
    }
    //copia e ordena as arestas em ordem crescente usando o MergeSort da equipe (RF7): O(E log E)
    vector<Aresta> ordenadas = arestas; //copia da lista original de arestas
    MergeSort(ordenadas, [criterio](const Aresta& a, const Aresta& b) {
        int pesoA = obterPeso(a, criterio);
        int pesoB = obterPeso(b, criterio);
        if (pesoA != pesoB) return pesoA < pesoB; //se os pesos forem diferentes, a aresta do menor peso vem primeiro
        if (a.origem != b.origem) return a.origem < b.origem; //se os pesos forem iguais, comparamos a origem dos portos
        return a.destino < b.destino;
    });

    //inicializa o union find com os n portos
    UnionFind uf(numPortos, modoUF);
    int componentes = numPortos; //a variavel começa com o numero total de portos

    //percorre todas as arestas em ordem crescente e adiciona se nao formar ciclo
    for (const Aresta& a : ordenadas) {
    //verificar se os identificadores do porto são validas
        if (a.origem < 0 || a.origem >= numPortos || a.destino < 0 || a.destino >= numPortos) {
            continue;
        }
        if (uf.unir(a.origem, a.destino)) { //verifica se dois portos pertencem a componentes diferentes
            res.arestasSelecionadas.push_back(a);
            res.custoTotal += a.custo;
            res.kmTotal += a.km;
            res.horasTotal += a.horas;
            componentes--;
            //conectou todos os portos em uma unica arvore
            if (componentes == 1) {
                break;
            }
        }
    }
    res.numComponentes = componentes;
    res.conexa = (componentes == 1);
    return res;
}