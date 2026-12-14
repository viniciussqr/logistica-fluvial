#ifndef heap_h
#define heap_h
#include <vector>
#include "Tipos.h"

using namespace std;

class MaxHeapPedidos {
private:
    vector<Pedido> dados;
    vector<int> posicaoID;  // mapeia pedido.id -> indice atual em dados, -1 se não estiver no heap

    //static para ela poder ser chamada pelo nome da classe, sem ser por meio de um objeto
    static size_t pai(size_t i) { return (i - 1)/2; }
    static size_t esq(size_t i) { return 2 * i + 1; }
    static size_t dir(size_t i) { return 2 * i + 2; }

    /*heap é representado como árvore binária dentro do vetor, se temos um elemento na posição 1
    pai está em (1 - 1)/2 = 0, filho esquerdo na posição 3 e o direito na 4*/

    static bool menorPrioridade(const Pedido& a, const Pedido& b);  // func para comparar dois pedidos, retorna true se a tem prioridade menor que b
    
    
    void capacidadeID(int id); //garante que o vetor posicaoID tenha espaço para armazenar a posição do ID recebido
    void colocarNaPosicao(size_t i, Pedido p);
    //faz o pedido subir ou descer no heap
    void siftUp(size_t i);
    void siftDown(size_t i, size_t n);

public:
    MaxHeapPedidos() = default;
    bool vazio() const { return dados.empty(); }
    size_t tam() const {return dados.size(); } //retorna a qtd de pedidos armazenados

    //RF5 — heap
    void inserir(const Pedido& p);
    Pedido consultarMax() const; //maior elemento fica na raiz, consultar a primeira posição (complexidade O(1))
    Pedido extrairMax(); // O(log n) com as alterações
    bool alterarPrioridade(int idPedido, int novaUrgencia);

    //construção em lote O(n) ou inserções sucessivas O(n log n)  
    void construirMaxHeap(const vector<Pedido>& lista);
    void construirInsercoes(const vector<Pedido>& lista);

    //relatório ordenado com heapsort
    static vector<Pedido> gerarRelatorioOrd(vector<Pedido> lista);
};
#endif