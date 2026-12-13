// src/gerador.cpp
// Gerador de instancias aleatorias para testes e benchmark (RF8).
// E um programa SEPARADO do app (tem seu proprio main).
//
// Uso:
//   ./gerador rede    N M arquivo [semente]
//   ./gerador pedidos K   arquivo [semente]
//
// A mesma semente sempre produz o mesmo arquivo (reprodutibilidade).
#include <fstream>
#include <iostream>
#include <random>
#include <string>

namespace {

void uso(const char* prog) {
    std::cerr << "Uso:\n"
              << "  " << prog << " rede    N M arquivo [semente]\n"
              << "  " << prog << " pedidos K   arquivo [semente]\n";
}

// Converte texto em int. Retorna false se nao for numero ou se sobrar lixo
// ("12abc" e rejeitado; std::stoi sozinho aceitaria e devolveria 12).
bool lerInt(const char* s, int& saida) {
    try {
        size_t pos = 0;                  // quantos caracteres o stoi consumiu
        saida = std::stoi(s, &pos);
        return s[pos] == '\0';           // true so se consumiu tudo
    } catch (...) {                      // nao era numero, ou estourou o int
        return false;
    }
}

// Gera uma rede com n portos e m rotas e grava em 'arquivo'.
//
// Estrategia:
//  1) Se m >= n-1, as primeiras n-1 rotas formam uma ARVORE aleatoria
//     (cada porto i liga a um porto anterior sorteado), tipo N.
//     Uma arvore liga todos os vertices, logo a rede e conexa.
//  2) As rotas restantes sao aleatorias (~20% dirigidas), sem lacos.
//
// Se m < n-1 nao ha como conectar todos: a rede pode sair desconexa.
//
// Complexidade: tempo O(n + m); memoria extra O(1) (grava direto no arquivo).
bool gerarRede(int n, int m, const std::string& arquivo, unsigned semente) {
    if (n < 0 || m < 0) { std::cerr << "N e M nao podem ser negativos\n"; return false; }
    // Sem 2 portos nao existe rota possivel (sem lacos).
    if (n < 2 && m > 0) { std::cerr << "Com menos de 2 portos, M deve ser 0\n"; return false; }

    std::ofstream out(arquivo);
    if (!out) { std::cerr << "Nao foi possivel criar '" << arquivo << "'\n"; return false; }

    std::mt19937 rng(semente);           // gerador pseudoaleatorio com semente fixa
    // Sorteia um inteiro uniforme em [a, b].
    auto sorteio = [&rng](int a, int b) {
        return std::uniform_int_distribution<int>(a, b)(rng);
    };
    // Escreve uma rota com km, horas e custo aleatorios.
    auto escreve = [&](int origem, int destino, bool dirigida) {
        int km = sorteio(1, 500);
        int horas = sorteio(1, 30);
        int custo = sorteio(100, 9000);
        out << origem << ' ' << destino << ' ' << km << ' ' << horas << ' '
            << custo << ' ' << (dirigida ? 'D' : 'N') << '\n';
    };

    // Cabecalho e portos (ids 0..n-1, como o lerRede exige).
    out << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) out << i << " Porto" << i << '\n';

    int escritas = 0;
    // Passo 1: arvore geradora aleatoria.
    // Invariante: apos inserir o porto i, os portos 0..i estao todos conectados.
    if (n >= 2 && m >= n - 1) {
        for (int i = 1; i < n; ++i) escreve(i, sorteio(0, i - 1), false);
        escritas = n - 1;
    }
    // Passo 2: rotas extras ate completar m.
    for (; escritas < m; ++escritas) {
        int origem = sorteio(0, n - 1);
        // Sorteia entre os n-1 portos diferentes da origem. Se o sorteado for
        // >= origem, desloca +1 para "pular" a origem (sem sorteio repetido).
        int destino = sorteio(0, n - 2);
        if (destino >= origem) ++destino;
        escreve(origem, destino, sorteio(1, 100) <= 20);   // ~20% dirigidas
    }

    // Descarrega o buffer e confere se a gravacao deu certo (disco cheio etc.).
    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << arquivo << "'\n"; return false; }
    return true;
}

// Gera k pedidos aleatorios e grava em 'arquivo'.
// Datas ficam em 2026-01-01..2026-12-28 (dia ate 28 evita datas invalidas
// como 30 de fevereiro). Com k grande, muitos pedidos caem na mesma data e na
// mesma urgencia, o que e bom para testar desempates e a busca binaria.
//
// Complexidade: tempo O(k); memoria extra O(1).
bool gerarPedidos(int k, const std::string& arquivo, unsigned semente) {
    if (k < 0) { std::cerr << "K nao pode ser negativo\n"; return false; }

    std::ofstream out(arquivo);
    if (!out) { std::cerr << "Nao foi possivel criar '" << arquivo << "'\n"; return false; }

    std::mt19937 rng(semente);
    auto sorteio = [&rng](int a, int b) {
        return std::uniform_int_distribution<int>(a, b)(rng);
    };

    out << k << '\n';
    for (int i = 1; i <= k; ++i) {
        int mes = sorteio(1, 12);
        int dia = sorteio(1, 28);
        // O "0" na frente de mes/dia < 10 mantem o formato AAAA-MM-DD,
        // necessario para a comparacao de strings == comparacao de datas.
        out << i << " Cliente" << i << " 2026-"
            << (mes < 10 ? "0" : "") << mes << '-'
            << (dia < 10 ? "0" : "") << dia << ' '
            << sorteio(1, 1000) << ' '     // peso (kg)
            << sorteio(50, 5000) << ' '    // valor do frete
            << sorteio(1, 5) << '\n';      // urgencia
    }

    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << arquivo << "'\n"; return false; }
    return true;
}

} // namespace

// Le os argumentos da linha de comando e despacha para o modo certo.
// Retorna 0 em sucesso e 1 em erro (convencao de shell, util em scripts).
int main(int argc, char* argv[]) {
    if (argc < 2) { uso(argv[0]); return 1; }
    std::string modo = argv[1];

    if (modo == "rede") {
        int n, m, semente = 42;          // 42 = semente padrao
        // Aceita 5 ou 6 argumentos (o 6o, a semente, e opcional).
        if (argc < 5 || argc > 6 || !lerInt(argv[2], n) || !lerInt(argv[3], m)
            || (argc == 6 && !lerInt(argv[5], semente))) {
            uso(argv[0]); return 1;
        }
        return gerarRede(n, m, argv[4], static_cast<unsigned>(semente)) ? 0 : 1;
    }
    if (modo == "pedidos") {
        int k, semente = 42;
        if (argc < 4 || argc > 5 || !lerInt(argv[2], k)
            || (argc == 5 && !lerInt(argv[4], semente))) {
            uso(argv[0]); return 1;
        }
        return gerarPedidos(k, argv[3], static_cast<unsigned>(semente)) ? 0 : 1;
    }

    uso(argv[0]);   // modo desconhecido
    return 1;
}