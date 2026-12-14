#include <iostream>
#include <cassert>
#include "../src/LeituraArquivos.h"
#include "../src/heap.h"

using namespace std;

int main() {
    vector<Pedido> pedidos;
    string erro;
    //testa leitura e heap com arquivo real 
    assert(lerPedidos("logisticafluvial/dados/pedidos.txt", pedidos, erro));
    assert(!pedidos.empty()); //verifica se o vetor de pedidos não está vazio
    MaxHeapPedidos heap;
    heap.construirMaxHeap(pedidos);
    assert(heap.tam() == pedidos.size()); //verifica se a qtd de elementos no heap é igual a qtd de pedidos no arquivo

    //verifica se max heap sempre entrega primeiro o pedido com maior urgência
    Pedido anterior = heap.extrairMax(); //extrairMax remove e retorna o pedido com maior prioridade no heap
    while (!heap.vazio()) {
        Pedido atual = heap.extrairMax(); //retira o pedido com mais prioridade atual e armazena
        assert(atual.urgencia <= anterior.urgencia); //compara a urgencia do atual com a do pedido anterior
        anterior = atual;
    }

    //testa desempate com dados/testes/pedidos_empate.txt
    vector<Pedido> empates; //vetor para armazenar os pedidos do arquivo teste
    if (lerPedidos("logisticafluvial/dados/testes/pedidos_empate.txt", empates, erro)) {
        MaxHeapPedidos heapEmpate; //cria um novo max heap para testar os pedidos com prioridades empatadas
        heapEmpate.construirMaxHeap(empates);
        Pedido primeiro = heapEmpate.consultarMax();
        cout << "Maior prioridade no empate -> ID: " << primeiro.id
             << " | Urgencia: " << primeiro.urgencia
             << " | Data: " << primeiro.data << endl;
    }

    //testa arquivo vazio (dados/testes/pedidos_vazio.txt)
    vector<Pedido> vazios;
    if (lerPedidos("logisticafluvial/dados/testes/pedidos_vazio.txt", vazios, erro)) {
        MaxHeapPedidos heapVazio;
        heapVazio.construirMaxHeap(vazios);
        assert(heapVazio.vazio());
    }
    cout << "Integracao LeituraArquivos + MaxHeapPedidos (RF5) ok!" << endl;
    return 0;
}