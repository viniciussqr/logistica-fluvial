#include "union_find.h"

//construtor, : modo(modoOp) é uma lista de inicialização, inicia o atributo modo com o valor recebido
UnionFind::UnionFind(int n, modoUnionF modoOp) : modo(modoOp) { //recebe a qtd de elementos e a estratégia
    pai.resize(n); //define o tamanho do vetor pai de acordo com a qtd de elementos
    rank.assign(n, 0); //cria ou redimensiona o vetor rank, preenche as posições com 0
    for (int i = 0; i < n; i++) {
        pai[i] = i; //inicializa cada elemento como seu próprio pai
    }
}

/*complexidade O(alpha(n)) amortizado com rank + path compression, O(n) no modo ingenuo
invariante: ao seguir os ponteiros pai[x], todos os vertices visitados pertencem a mesma raiz
a func deve encontrar a raiz do conjunto ao qual o elemento pertence*/
int UnionFind::find(int x) {
    if (modo == modoUnionF::RANK_PATH_COMPRESS) {
        if (pai[x] != x) { //verifica se o elemento não é a raiz
            pai[x] = find(pai[x]); //compressao de caminho, aponta direto para a raiz
        }
        return pai[x];
    }
/*modo ingenuo e RANK, sobe na arvore sem alterar os ponteiros
complexidades:
ingenuo O(n) no pior caso
RANK O(log n) no pior caso*/
    while (pai[x] != x) { //verifica se o elemento é o próprio pai
        x = pai[x]; //sobe para o elemento pai, até encontrar a raiz
    }
    return x;
}

//une os conjuntos de x e y, retorna true se estavam separados e foram unidos
bool UnionFind::unir(int x, int y) {
    //encontramos os representantes dos elementos x e y
    int raizX = find(x);
    int raizY = find(y);

    if (raizX == raizY) { //verifica se são do mesmo conjunto
        return false; //estao na mesma componente, adicionar a aresta entre eles criaria um ciclo no kruskal
    }
    if (modo == modoUnionF::INGENUO) {
        pai[raizY] = raizX; //raiz de y aponta para a de x
        return true;
    }
    //union by rank (RANK ou RANK_PATH_COMPRESS), anexa a arvore mais baixa sob a raiz da mais alta
    if (rank[raizX] < rank[raizY]) { //compara os ranks de duas arvores
        pai[raizX] = raizY; //x fica abaixo de y
    } else if (rank[raizX] > rank[raizY]) {
        pai[raizY] = raizX; //y fica abaixo de x
    } else { //se forem iguais, escolhe uma raiz para ser a nova
        pai[raizY] = raizX;
        rank[raizX]++; //aumenta o rank em 1 porque a união pode aumentar a altura da arvore (união com mesma altura)
    }

    return true;
}
//verificar se dois elementos pertencem ao mesmo conjunto
bool UnionFind::conectados(int x, int y) {
    return find(x) == find(y); //find para encontrar os representantes, se forem iguais, true
}

/*as operções find, unir e conectados tem complexidade 
ingenuo: O(n) no pior caso 
RANK: O(log n) no pior caso 
RANK + compressão: O(alpha(n)) amortizado*/