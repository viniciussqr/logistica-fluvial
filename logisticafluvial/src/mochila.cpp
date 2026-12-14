#include <iostream>
#include <vector>
#include <limits>
#include "mochila.h"
#include "Tipos.h"

using namespace std;

void CadastrarPedido(vector<Pedido>& pedidos) {
    Pedido pedido{};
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
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    AdicionarPedido(pedidos, pedido);
    cout << "\nPedido cadastrado com sucesso!\n";
}

void ExibirPedido(const Pedido &pedido){
    cout << "----------------------\n";
    cout<<"Id: "<<pedido.id<< endl;
    cout<<"Cliente: "<< pedido.cliente<< endl;
    cout<<"Data: "<< pedido.data<<endl;
    cout<<"Peso: "<< pedido.pesoKg<< " | Valor: "<<pedido.valorFrete<< "R$"<<endl;
    cout<<"Urgencia: Nivel "<< pedido.urgencia<<endl;
}

void ListarPedidos(const vector<Pedido>& pedidos) {

    cout << "\n========== LISTA DE PEDIDOS ==========\n";
    if (pedidos.empty()) {
        cout << "Nenhum pedido cadastrado ou carregado.\n";
        return;
    }
    cout << "Total de pedidos: " << pedidos.size() << "\n";
    for (const Pedido& pedido : pedidos) {
        ExibirPedido(pedido);
    }
    cout << std::string(20, '*') << "\n";
}

void AdicionarPedido(vector<Pedido> &pedidos, Pedido pedido ){
    pedidos.push_back(pedido);
}

ResultadoMochila MochilaRecursiva( const vector<Pedido>& pedidos,int capacidade,int n) {
    ResultadoMochila resultado;
    resultado.valorTotal = 0;

    // Caso base: não existem mais pedidos para analisar
    if (n == 0) {
        return resultado;
    }

    const Pedido& atual = pedidos[n - 1];

    // Se o pedido não couber, não podemos incluí-lo
    if (atual.pesoKg > capacidade) {
        return MochilaRecursiva(pedidos, capacidade, n - 1);
    }

    // Opção 1: não incluir o pedido atual
    ResultadoMochila naoIncluir =
        MochilaRecursiva(pedidos, capacidade, n - 1);

    // Opção 2: incluir o pedido atual
    ResultadoMochila incluir =
        MochilaRecursiva(pedidos, capacidade - atual.pesoKg, n - 1);

    incluir.valorTotal += atual.valorFrete;
    incluir.pedidosSelecionados.push_back(atual);

    // Retorna a alternativa com maior valor
    if (incluir.valorTotal > naoIncluir.valorTotal) {
        return incluir;
    }

    return naoIncluir;
}

ResultadoMochila MochilaProgramacaoDinamica(const vector<Pedido>& pedidos, int capacidade) {
    int n = pedidos.size();

    // Criação da matriz de programação dinâmica
    vector<vector<int>> dp(
        n + 1,
        vector<int>(capacidade + 1, 0)
    );

    // Preenchimento da matriz
    for (int i = 1; i <= n; i++) {

        int pesoAtual = pedidos[i - 1].pesoKg;
        int valorAtual = pedidos[i - 1].valorFrete;

        for (int c = 0; c <= capacidade; c++) {

            // Se o pedido não couber, mantém o resultado anterior
            if (pesoAtual > c) {
                dp[i][c] = dp[i - 1][c];
            }else {
                int naoIncluir = dp[i - 1][c];
                int incluir = valorAtual + dp[i - 1][c - pesoAtual];
                dp[i][c] = (incluir > naoIncluir) ? incluir : naoIncluir;
            }
        }
    }

    // Montagem do resultado
    ResultadoMochila resultado;
    resultado.valorTotal = dp[n][capacidade];

    // Reconstrução dos pedidos selecionados
    int c = capacidade;

    for (int i = n; i > 0; i--) {

        if (dp[i][c] != dp[i - 1][c]) {

            resultado.pedidosSelecionados.push_back(
                pedidos[i - 1]
            );
            c -= pedidos[i - 1].pesoKg;
        }
    }
    return resultado;
}

ResultadoMochila MochilaGulosa(const vector<Pedido>& pedidos, int capacidade) {
    // Copia os pedidos para não alterar o vetor original
    vector<Pedido> pedidosOrdenados = pedidos;

    // Ordena pela maior relação valor/peso - Alterar para fazer aq ordenação sem o sort.
    // Ordenação manual por inserção (Insertion Sort)
for (int i = 1; i < pedidosOrdenados.size(); i++) {

    Pedido atual = pedidosOrdenados[i];
    int j = i - 1;

    // Move os pedidos com menor valor por kg para a direita
    while (j >= 0) {

        double razaoAtual;
        double razaoAnterior;

        // Trata pedidos com peso zero
        if (atual.pesoKg == 0) {
            razaoAtual = atual.valorFrete > 0 ? 1e18 : 0;
        }
        else {
            razaoAtual = static_cast<double>(atual.valorFrete) / atual.pesoKg;
        }

        if (pedidosOrdenados[j].pesoKg == 0) {
            razaoAnterior = pedidosOrdenados[j].valorFrete > 0 ? 1e18 : 0;
        }
        else {
            razaoAnterior = static_cast<double>(pedidosOrdenados[j].valorFrete) / pedidosOrdenados[j].pesoKg;
        }
        if (razaoAnterior >= razaoAtual) {
            break;
        }
        pedidosOrdenados[j + 1] = pedidosOrdenados[j];
        j--;
    }
    pedidosOrdenados[j + 1] = atual;
}

    ResultadoMochila resultado;
    resultado.valorTotal = 0;

    int pesoUtilizado = 0;

    // Percorre os pedidos na ordem gulosa
    for (const Pedido& pedido : pedidosOrdenados) {

        // Verifica se o pedido cabe na capacidade restante
        if (pesoUtilizado + pedido.pesoKg <= capacidade) {

            resultado.pedidosSelecionados.push_back(pedido);

            pesoUtilizado += pedido.pesoKg;
            resultado.valorTotal += pedido.valorFrete;
        }
    }

    return resultado;
}