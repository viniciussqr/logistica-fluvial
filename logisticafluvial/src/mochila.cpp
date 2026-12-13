#include <iostream>
#include <vector>
#include "mochila.h"
#include "tipos.h"

using namespace std;

void CadastrarPedido(Pedido &pedido) {
    cout << "**********************\n";
    cout << "Digite o nome do cliente: ";
    getline(cin >> ws, pedido.cliente); //ws é pra permitir o uso de espaços no nome.

    cout << "Digite a data (AAAA-MM-DD): ";
    cin >> pedido.data;
    cout<< "Digite o id do pedido:";
    cin>>pedido.id;
    cout << "Digite o peso do pedido (kg): ";
    cin >> pedido.pesoKg;
    cout << "Digite o valor do frete: ";
    cin >> pedido.valorFrete;
    cout << "Digite a urgencia (1 a 5): ";
    cin >> pedido.urgencia;
}

void ExibirPedido(const Pedido &pedido){
    cout<<"Detalhes do pedido: "<<pedido.id<< endl;
    cout<<"Cliente: "<< pedido.cliente<< endl;
    cout<<"Data: "<< pedido.data<<endl;
    cout<<"Peso: "<< pedido.pesoKg<< " | Valor: "<<pedido.valorFrete<< "R$"<<endl;
    cout<<"Urgencia: Nivel "<< pedido.urgencia<<endl;
}

void AdicionarPedido( 
    vector<Pedido> &pedidos,
    Pedido pedido ){
    pedidos.push_back(pedido);
}


int MochilaRecursiva(
    const vector<Pedido>& pedidos,
    int capacidade,
    int n) {
    if (n == 0 || capacidade == 0) {
        return 0;
    }

    // Pedido que estamos avaliando
    int pesoAtual = pedidos[n - 1].pesoKg;
    int valorAtual = pedidos[n - 1].valorFrete;

    if (pesoAtual > capacidade) {
        return MochilaRecursiva(pedidos, capacidade, n - 1);
    }

    int naoIncluir = MochilaRecursiva(
        pedidos,
        capacidade,
        n - 1
    );

    int incluir = valorAtual + MochilaRecursiva(
        pedidos,
        capacidade - pesoAtual,
        n - 1
    );

    return (incluir > naoIncluir) ? incluir : naoIncluir;
}
