#include <iostream>
#include <cassert> //para usar o assert()
#include "../src/heap.h"

using namespace std;

int main() {
    vector<Pedido> pedidos = {
        {101, "MercadoCoari", "2026-11-20", 800, 2400, 4},
        {102, "FarmaciaTefe", "2026-11-18", 150, 900, 5},
        {103, "ConstrutoraParintins", "2026-11-25", 2000, 4100, 2},
        {104, "HospitalManacapuru", "2026-11-15", 300, 1500, 5}
    };
    MaxHeapPedidos heap;
    heap.construirMaxHeap(pedidos); //construirMaxHeap recebe o vetor de pedidos e constroi o max heap com o floyd
    
    //pedidos com maior urgencia são prioridade, entre 102 e 104 (5) o pedido com a data mais antiga vence
    assert(heap.consultarMax().id == 104); //verificando se o pedido com maior prioridade tem o ID 104

    MaxHeapPedidos heapInsercoes;
    heapInsercoes.construirInsercoes(pedidos); //insere os pedidos individualmente, usando inserir() e siftup()

    assert(heapInsercoes.tam() == 4); //verifica se os 4 foram inseridos
    assert(heapInsercoes.consultarMax().id == 104); //verifica se o pedido com mais prioridade é o 104

    //alterar a urgência do pedido 103 de 2 para 5
    assert(heap.alterarPrioridade(103, 5));
    
    //extração dos pedidos (testa se o siftdown tá reorganizando o heap a cada remoção)
    assert(heap.extrairMax().id == 104);
    assert(heap.extrairMax().id == 102);
    assert(heap.extrairMax().id == 103);
    assert(heap.extrairMax().id == 101);
    assert(heap.vazio()); //confirma que todos os pedidos foram removidos

    //relatório com heapsort, recebe o vetor original e retorna outro vetor com os pedidos organizados em ordem decrescente
    vector<Pedido> relatorio = MaxHeapPedidos::gerarRelatorioOrd(pedidos); //chamada feita direto pela classe por causa do static
    assert(relatorio.size() == 4); //verifica se o relatorio tem os 4 pedidos
    assert(relatorio[0].id == 104);
    assert(relatorio[1].id == 102);
    assert(relatorio[2].id == 101);
    assert(relatorio[3].id == 103); //alterou a urgencia para 5, mas no heap e não no original

    /*quando executa MaxHeapPedidos::gerarRelatorioOrd(pedidos) a func recebe os dados originais
    a ordem do relatório é pedidos: 104, 102, 101 e 103*/

    cout<< "Teste max heap funcionou!" << endl;
    return 0;

}
