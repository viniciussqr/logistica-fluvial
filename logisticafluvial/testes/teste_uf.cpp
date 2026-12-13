#include <iostream>
#include <cassert>
#include "../src/union_find.h"

using namespace std;

void testarModo(modoUnionF modo) {
    UnionFind uf(5, modo);

    //teste inicial, cada porto esta isolado
    //assert verifica a condição durante a execução
    assert(!uf.conectados(0, 1));
    assert(!uf.conectados(2, 3));

    //teste de união de componentes {0, 1} e {2, 3}
    assert(uf.unir(0, 1));
    assert(uf.unir(2, 3)); //aqui a estrutura passa a ter dois conjuntos
    //confirmação se as uniões foram feitas corretamente
    assert(uf.conectados(0, 1));
    assert(uf.conectados(2, 3));
    assert(!uf.conectados(0, 3));

    //teste de união de um elemento com ele mesmo
    assert(!uf.unir(4, 4)); //retorna false

    //teste de ciclo, tenta unir vertices ja conectados, retorna false (ciclo)
    assert(!uf.unir(1, 0));

    //união dos dois grupos {0, 1, 2, 3}, deixando 4 isolado
    assert(uf.unir(1, 2));
    assert(uf.conectados(0, 3)); //verifica se os elementos 0 e 3 estão conectados
    assert(!uf.conectados(0, 4)); //verifica se o 4 continua separado

    //testar se o 4 pode ser conectado ao conjunto anterior
    assert(uf.unir(3, 4));
    assert(uf.conectados(0, 4));
}

int main() {
    testarModo(modoUnionF::INGENUO);
    testarModo(modoUnionF::RANK);
    testarModo(modoUnionF::RANK_PATH_COMPRESS);

    cout << "Teste Union-Find (3 modos) ok!" << endl;
    return 0;
}