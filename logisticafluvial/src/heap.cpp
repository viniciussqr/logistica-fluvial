#include "heap.h"
#include <stdexcept>
#include <utility> //para usar o move(), transferir 

/*a maior urgencia vence, se empartar a data mais antiga ganha
retorna true se a tem menos prioridade que b*/
bool MaxHeapPedidos::menorPrioridade(const Pedido& a, const Pedido& b) {
    if (a.urgencia != b.urgencia) {
        return a.urgencia < b.urgencia;
    }
    return a.data > b.data; //a data mais recente (maior) tem menos prioridade
}

//garante que o vetor posicaoID tenha espaço para armazenar o ID recebido
void MaxHeapPedidos::capacidadeID(int id) {
    if (id >= 0 && static_cast<size_t>(id) >= posicaoID.size()) {
        posicaoID.resize(id + 1, -1); //aumenta o tamanho do vetor e preenche com -1 (que não tem nenhum pedido associado a posição)
    }
}

//colocar o pedido na posição e atualiza o vetor posicaoID
void MaxHeapPedidos::colocarNaPosicao(size_t i, Pedido p) {
    if (p.id >= 0) {
        capacidadeID(p.id);
        posicaoID[p.id] = static_cast<int>(i);
    }
    dados[i] = move(p);
}

/*complexidade: O(log n)
invariante: a propriedade do max-heap vale para todo o vetor, menos entre i e pai(i)*/
void MaxHeapPedidos::siftUp(size_t i) {
    Pedido valor = move(dados[i]);
    while (i > 0 && menorPrioridade(dados[pai(i)], valor)) {
        colocarNaPosicao(i, move(dados[pai(i)]));
        i = pai(i);
    }
    colocarNaPosicao(i, move(valor));
}
/*guarda o pedido que será reposicionado > compara sua prioridade com a do pai e realiza trocas enquanto
o pedido tiver mais prioridade, até encontrar a posição correta*/

/*complexidade O(log n)
invariante: subarvores enraizadas em esq(i) e dir(i) são max heap dentro dos primeiros n elementos*/
void MaxHeapPedidos::siftDown(size_t i, size_t n) {
    Pedido valor = move(dados[i]);
    while(esq(i) < n) { //enquanto tem filho esq
        size_t maior = esq(i); //atribui maior prioridade para o filho esq
        //verifica se tem filho dir e se tem mais prioridade, se sim, escolhe o dir
        if (dir(i) < n && menorPrioridade(dados[maior], dados[dir(i)])) {
            maior = dir(i);
        }
       if (!menorPrioridade(valor, dados[maior])) { //se tiver na posição ideal de prioridade finaliza
            break;
        }
        colocarNaPosicao(i, move(dados[maior])); //se não, troca com o filho de mais prioridade e continua
        i = maior;
    }
    colocarNaPosicao(i, move(valor));
}

//complexidade: O(log n), inserir e garantir a propriedade do max heap
void MaxHeapPedidos::inserir(const Pedido& p) {
    dados.push_back(p); //insere na ultima posição disponível
    size_t idx = dados.size() - 1; //indice onde foi inserido
    if (p.id >= 0) {
        capacidadeID(p.id);
        posicaoID[p.id] = static_cast<int>(idx);
    }
    siftUp(idx); //reorganiza o heap
}

//complexidade O(1)
Pedido MaxHeapPedidos::consultarMax() const {
    if (dados.empty()) {
        throw runtime_error("Heap vazio: nenhum pedido para consultar");
    }
    return dados[0]; //se não estiver vazia, retorna o primeiro elemento do vetor (raiz)
}

//remover e retornar o pedido com maior prioridade, complexidade O(log n)
Pedido MaxHeapPedidos::extrairMax() {
    if (dados.empty()) {
        throw runtime_error("Heap vazio: nenhum pedido para extrair");
    }
    Pedido maximo = move(dados[0]); //guarda o pedido de maior prioridade
    if (maximo.id >= 0 && static_cast<size_t>(maximo.id) < posicaoID.size()) { //verifica se o ID é valido e se existe posição no vetor
        posicaoID[maximo.id] = -1; //marca o pedido como ausente no heap
    }
    if (dados.size() == 1) { //verifica se existe só um pedido
        dados.pop_back();
        return maximo;
    }
    Pedido ultimo = move(dados.back()); //guarda o ultimo pedido
    dados.pop_back(); //remove a posição
    colocarNaPosicao(0, move(ultimo)); //coloca o ultimo elemento na raiz
    siftDown(0, dados.size()); //reorganiza o heap, o ultimo elemento pode não ter a maior prioridade
    return maximo; //retorna o pedido removido
}

//alterar a urgencia usando o ID, complexidade O(log n)
bool MaxHeapPedidos::alterarPrioridade(int idPedido, int novaUrgencia) {
    if (idPedido < 0 || static_cast<size_t>(idPedido) >= posicaoID.size()) { //verifica se o ID não é valido ou fora do tamanho do vetor
        return false;
    }
    int idx = posicaoID[idPedido]; //localiza o pedido pela posição atual no heap
    if (idx < 0 || static_cast<size_t>(idx) >= dados.size()) { //se a posição for inválida não tem como alterar
        return false;
    }
    int urgenciaAntiga = dados[idx].urgencia; //guarda a urgencia antiga
    dados[idx].urgencia = novaUrgencia; //att a urgencia do pedido
    if (novaUrgencia > urgenciaAntiga) {
        siftUp(static_cast<size_t>(idx));
    } else if (novaUrgencia < urgenciaAntiga) {
        siftDown(static_cast<size_t>(idx), dados.size());
    }
    return true;
}

/*construcao de max heap com algoritmo de floyd (lote, recebe uma lista e transforma em heap)
complexidade O(n), já que não tem inserção especifica para cada pedido, a construção usa a estrutura
da arvore e só reorganiza os elementos
invariante: ao iniciar cada iteracao para i, todas as subarvores de indices > i ja sao max heap*/
void MaxHeapPedidos::construirMaxHeap(const vector<Pedido>& lista) {
    dados.clear();
    posicaoID.clear();
    dados.resize(lista.size()); //reserva o tamanho necessario
    for (size_t i = 0; i < lista.size(); i++) {
        colocarNaPosicao(i, lista[i]); //copia os pedidos para o heap e atualizam o ID
    }
    /*os pedidos ainda não seguem a prioridade do max heap
    partindo dos ultimos nós que tem filhos e indo para a raiz > usar o siftdown*/
    for (size_t i = dados.size() / 2; i-- > 0;) {
        siftDown(i, dados.size());
    }
}

//construcao por inserção individual, complexidade O(n log n) já que cada inserção pode custar O(log n)
void MaxHeapPedidos::construirInsercoes(const vector<Pedido>& lista) {
    dados.clear();
    posicaoID.clear();
    dados.reserve(lista.size()); 
    for (const Pedido& p : lista) {
        inserir(p); //insere os pedidos individualmente com a func inserir (que usa siftup para a prioridade)
    }
}

//heapsort para gerar relatorio em ordem decrescente de prioridade, complexidade O(n log n)
vector<Pedido> MaxHeapPedidos::gerarRelatorioOrd(vector<Pedido> lista) {
    MaxHeapPedidos heap; //heap auxiliar para ordenar sem mudar a lista original
    heap.construirMaxHeap(lista); //constroi o heap (usa o floyd para organizar os pedidos)
    vector<Pedido> ordenado; //para guardar a ordem
    ordenado.reserve(lista.size()); 
    while (!heap.vazio()) {
        ordenado.push_back(heap.extrairMax()); //extrai o pedido com mais prioridade enquanto tiver pedidos no heap
    }
    return ordenado;
}