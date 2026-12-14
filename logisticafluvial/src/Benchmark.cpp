// src/Benchmark.cpp
// Medicao de tempo, estatistica e gravacao de CSV dos experimentos.
//
// Regras do enunciado atendidas aqui:
//  - std::chrono::steady_clock, compilado com -O2;
//  - 8 tamanhos de entrada por experimento (minimo exigido: 6), dobrando a cada passo;
//  - 5 execucoes por ponto (minimo exigido: 5), com media E desvio;
//  - para cada ponto, a razao tempo / f(n) (tende a uma constante se a teoria vale).
#include "Benchmark.h"
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include "Tipos.h"
#include "heap.h"
#include "union_find.h"
#include "mergesort.h"
#include "mochila.h"

namespace {

constexpr int REPETICOES = 5;      // execucoes por ponto
constexpr int NUM_TAMANHOS = 8;    // tamanhos por experimento

// Evita que o compilador (-O2) descarte o codigo medido: cada experimento
// devolve um numero que depende do resultado, e somamos nesta variavel
// 'volatile' (o compilador e obrigado a realmente escreve-la).
volatile long long sumidouro = 0;

struct Estatistica {
    double media;    // em ms
    double desvio;   // desvio padrao AMOSTRAL (divide por n-1), em ms
};

// Calcula media e desvio padrao amostral de 'v'. Complexidade: O(v.size()).
// Dividimos por n-1 (e nao n) porque 5 execucoes sao uma AMOSTRA do
// comportamento do algoritmo, nao a populacao inteira.
Estatistica estatistica(const std::vector<double>& v) {
    double soma = 0;
    for (double x : v) soma += x;
    double media = soma / static_cast<double>(v.size());
    double quad = 0;
    for (double x : v) quad += (x - media) * (x - media);
    double desvio = v.size() > 1 ? std::sqrt(quad / static_cast<double>(v.size() - 1)) : 0.0;
    return {media, desvio};
}

// Mede uma operacao 'REPETICOES' vezes.
//  - preparar(): cria a entrada. FICA FORA do cronometro, para medir so o
//    algoritmo (gerar/copiar a entrada nao e o que queremos comparar).
//    Uma entrada NOVA por repeticao, para nenhuma execucao pegar dados ja
//    modificados pela anterior.
//  - executar(entrada): roda o algoritmo e devolve um long long que
//    depende do resultado (anti-otimizacao, vai para o 'sumidouro').
// Complexidade: REPETICOES x (custo de preparar + custo de executar).
template <typename Preparar, typename Executar>
Estatistica medir(Preparar preparar, Executar executar) {
    std::vector<double> tempos;
    tempos.reserve(REPETICOES);
    for (int r = 0; r < REPETICOES; ++r) {
        auto entrada = preparar();
        auto t0 = std::chrono::steady_clock::now();
        long long resultado = executar(entrada);
        auto t1 = std::chrono::steady_clock::now();
        sumidouro = sumidouro + resultado;
        tempos.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
    }
    return estatistica(tempos);
}

// Abre o CSV (criando a pasta, se preciso) e escreve o cabecalho.
// Colunas:
//   experimento, caso, variante, n, media_ms, desvio_ms, f_n, razao_ns
// 'razao_ns' = media / f(n), em nanossegundos por unidade de f(n).
bool abrirCsv(const std::string& caminho, std::ofstream& out) {
    std::filesystem::path p(caminho);
    if (p.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
    }
    out.open(caminho);
    if (!out) { std::cerr << "Nao foi possivel criar '" << caminho << "'\n"; return false; }
    out << "experimento,caso,variante,n,media_ms,desvio_ms,f_n,razao_ns\n";
    return true;
}

// Grava uma linha do CSV e mostra o mesmo ponto na tela.
void registrar(std::ofstream& out, const std::string& exp, const std::string& caso,
               const std::string& variante, long long n, Estatistica e, double fn) {
    double razaoNs = e.media * 1e6 / fn;    // ms -> ns, dividido por f(n)
    out << exp << ',' << caso << ',' << variante << ',' << n << ','
        << e.media << ',' << e.desvio << ',' << fn << ',' << razaoNs << '\n';
    std::cout << "  " << exp << " " << caso << " " << variante << " n=" << n
              << "  media=" << e.media << " ms  desvio=" << e.desvio << " ms\n";
}

// f(n) usadas nas razoes.
double fLinear(long long n)  { return static_cast<double>(n); }
double fNLogN(long long n)   { return static_cast<double>(n) * std::log2(static_cast<double>(n)); }
double fQuadr(long long n)   { return static_cast<double>(n) * static_cast<double>(n); }
double fExpon(long long n)   { return std::pow(2.0, static_cast<double>(n)); }

// ---------------------------------------------------------------- E1 ----

// Data valida a partir de um indice k >= 0: cada k vira uma data DIFERENTE,
// e datas maiores em k sao datas maiores como texto (formato AAAA-MM-DD fixo,
// ano com 4 digitos). Serve so para fabricar ordem total nos pedidos.
std::string dataDoIndice(int k) {
    int dia = k % 28 + 1;
    int mes = (k / 28) % 12 + 1;
    int ano = 1000 + k / 336;
    return std::to_string(ano) + (mes < 10 ? "-0" : "-") + std::to_string(mes)
         + (dia < 10 ? "-0" : "-") + std::to_string(dia);
}

Pedido pedido(int id, int urgencia, int indiceData) {
    return Pedido{id, "Cliente" + std::to_string(id), dataDoIndice(indiceData), 100, 1000, urgencia};
}

// PIOR CASO das insercoes: os pedidos chegam em prioridade CRESCENTE, entao
// cada novo pedido e o de maior prioridade ate ali e sobe ate a raiz
// (log n trocas por insercao => n log n no total).
// Prioridade = (urgencia maior vence; empate: data MAIS ANTIGA vence). Logo:
// urgencia nao-decrescente com i, e, dentro da mesma urgencia, data decrescente.
std::vector<Pedido> pedidosPiorCaso(int n) {
    std::vector<Pedido> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i)
        v.push_back(pedido(i, 1 + static_cast<int>(static_cast<long long>(i) * 5 / n), n - i));
    return v;
}

// CASO ALEATORIO: urgencia e data sorteadas. Em media, inserir em ordem
// aleatoria custa O(1) por insercao (a maioria dos elementos quase nao sobe),
// entao as DUAS construcoes ficam proximas de O(n). O relatorio deve discutir
// essa diferenca em relacao ao pior caso.
std::vector<Pedido> pedidosAleatorios(int n, unsigned semente) {
    std::mt19937 rng(semente);
    std::vector<Pedido> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i)
        v.push_back(pedido(i, static_cast<int>(rng() % 5) + 1, static_cast<int>(rng() % 100000)));
    return v;
}

// Roda as duas construcoes sobre um mesmo conjunto de entradas.
// 'gerar' devolve a lista de n pedidos (uma nova a cada repeticao).
template <typename Gerar>
void e1PorCaso(std::ofstream& out, const std::string& caso, Gerar gerar) {
    for (int i = 0; i < NUM_TAMANHOS; ++i) {
        int n = 5000 << i;          // 5.000, 10.000, ... 640.000 (dobra a cada passo)

        // Constroi-Max-Heap (Floyd): teoria O(n).
        Estatistica a = medir(
            [&] { return gerar(n); },
            [](const std::vector<Pedido>& lista) {
                MaxHeapPedidos h;
                h.construirMaxHeap(lista);
                return static_cast<long long>(h.consultarMax().id);
            });
        registrar(out, "E1", caso, "construir_O(n)", n, a, fLinear(n));

        // n insercoes sucessivas: teoria O(n lg n) no pior caso.
        Estatistica b = medir(
            [&] { return gerar(n); },
            [](const std::vector<Pedido>& lista) {
                MaxHeapPedidos h;
                h.construirInsercoes(lista);
                return static_cast<long long>(h.consultarMax().id);
            });
        registrar(out, "E1", caso, "insercoes_O(nlgn)", n, b, fNLogN(n));
    }
}

// Gera n pedidos sinteticos com pesos em [1, 50] e valores em [10, 509] para E3.
// Complexidade: O(n).
std::vector<Pedido> pedidosMochila(int n, unsigned semente) {
    std::mt19937 rng(semente);
    std::vector<Pedido> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i) {
        int peso = static_cast<int>(rng() % 50) + 1;
        int valor = static_cast<int>(rng() % 500) + 10;
        v.push_back(pedido(i + 1, 3, i));
        v.back().pesoKg = peso;
        v.back().valorFrete = valor;
    }
    return v;
}

// Ordenacao por insercao (Insertion Sort) escrita pela equipe para o E4.
// Complexidade: O(n^2) no pior/caso medio, O(n) no melhor caso; espaco O(1).
// Invariante do laco externo: ao iniciar a iteracao i, o subvetor v[0..i-1]
// contem os mesmos elementos originais de 0..i-1, ja ordenados segundo 'comp'.
template <typename T, typename Compare>
void insertionSort(std::vector<T>& v, Compare comp) {
    int n = static_cast<int>(v.size());
    for (int i = 1; i < n; ++i) {
        T chave = v[i];
        int j = i - 1;
        while (j >= 0 && comp(chave, v[j])) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = chave;
    }
}

// Gera n pedidos com datas sorteadas para o experimento E4.
// Complexidade: O(n).
std::vector<Pedido> pedidosOrdenacao(int n, unsigned semente) {
    std::mt19937 rng(semente);
    std::vector<Pedido> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i)
        v.push_back(pedido(i + 1, 3, static_cast<int>(rng() % (n * 2 + 1))));
    return v;
}


// ---------------------------------------------------------------- E2 ----

// Entrada do E2: m consultas find sorteadas (preparadas FORA do cronometro).
struct EntradaE2 {
    int n;
    std::vector<int> consultas;
};

// Executa a carga do E2 num UnionFind do modo dado e devolve um numero
// que depende do resultado.
//  1) n-1 unioes unir(i, i-1), i = 1..n-1. No modo INGENUO, unir(x, y)
//     pendura a raiz de y na raiz de x; aqui a raiz do conjunto anterior
//     (i-1) vira filha de i, entao o conjunto vira uma CADEIA de altura n-1.
//     (Com rank, as mesmas unioes geram arvores baixas.)
//  2) m consultas find em elementos aleatorios. No ingenuo cada find sobe,
//     em media, ~n/2 niveis => n*m no total; com rank, O(log n) por find;
//     com rank + path compression, ~O(1) amortizado.
// Complexidade: O(n + m * custo_do_find).
long long cargaE2(modoUnionF modo, const EntradaE2& e) {
    UnionFind uf(e.n, modo);
    for (int i = 1; i < e.n; ++i) uf.unir(i, i - 1);
    long long soma = 0;
    for (int q : e.consultas) soma += uf.find(q);
    return soma;
}

} // namespace

bool benchmarkE1(const std::string& caminhoCsv) {
    std::ofstream out;
    if (!abrirCsv(caminhoCsv, out)) return false;
    std::cout << "E1: Constroi-Max-Heap x n insercoes (" << NUM_TAMANHOS << " tamanhos x "
              << REPETICOES << " execucoes)\n";
    e1PorCaso(out, "pior_caso", [](int n) { return pedidosPiorCaso(n); });
    e1PorCaso(out, "aleatorio", [](int n) { return pedidosAleatorios(n, 42); });
    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << caminhoCsv << "'\n"; return false; }
    std::cout << "Gravado em " << caminhoCsv << "\n";
    return true;
}

bool benchmarkE2(const std::string& caminhoCsv) {
    std::ofstream out;
    if (!abrirCsv(caminhoCsv, out)) return false;
    std::cout << "E2: Union-Find ingenuo x rank x rank+path compression ("
              << NUM_TAMANHOS << " tamanhos x " << REPETICOES << " execucoes)\n";

    struct Variante { const char* nome; modoUnionF modo; double (*f)(long long); };
    // f(n) por variante, com m = n consultas:
    //   ingenuo        -> Theta(n * m) = n^2
    //   rank           -> Theta(m lg n) = n lg n
    //   rank + PC      -> Theta(m alfa(n)) ~ n
    const Variante variantes[] = {
        {"ingenuo_O(n2)",       modoUnionF::INGENUO,            fQuadr},
        {"rank_O(nlgn)",        modoUnionF::RANK,               fNLogN},
        {"rank_pc_O(n_alfa)",   modoUnionF::RANK_PATH_COMPRESS, fLinear},
    };

    for (int i = 0; i < NUM_TAMANHOS; ++i) {
        int n = 500 << i;           // 500, 1.000, ... 64.000 (o ingenuo e quadratico)
        for (const Variante& v : variantes) {
            Estatistica e = medir(
                [&] {
                    EntradaE2 en;
                    en.n = n;
                    std::mt19937 rng(7);
                    en.consultas.resize(n);                       // m = n consultas
                    for (int& q : en.consultas) q = static_cast<int>(rng() % n);
                    return en;
                },
                [&](const EntradaE2& en) { return cargaE2(v.modo, en); });
            registrar(out, "E2", "cadeia", v.nome, n, e, v.f(n));
        }
    }
    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << caminhoCsv << "'\n"; return false; }
    std::cout << "Gravado em " << caminhoCsv << "\n";
    return true;
}

// E3: Mochila recursiva ingenua O(2^n) x Programacao Dinamica O(n * W).
// Usa 6 tamanhos (16, 18, 20, 22, 24, 26) e capacidade fixa W = 200, para que
// a versao exponencial execute em poucos segundos sem travar.
bool benchmarkE3(const std::string& caminhoCsv) {
    std::ofstream out;
    if (!abrirCsv(caminhoCsv, out)) return false;
    constexpr int W = 200;
    const int tamanhos[] = {16, 18, 20, 22, 24, 26};
    std::cout << "E3: Mochila recursiva O(2^n) x PD O(n*W) (W=" << W << ", 6 tamanhos x "
              << REPETICOES << " execucoes)\n";

    // Invariante: ao iniciar cada iteracao, os tamanhos anteriores ja tiveram
    // media, desvio e razao tempo/f(n) registrados no CSV para ambas as versoes.
    for (int n : tamanhos) {
        Estatistica rec = medir(
            [&] { return pedidosMochila(n, 42); },
            [&](const std::vector<Pedido>& lista) {
                return static_cast<long long>(MochilaRecursiva(lista, W, n).valorTotal);
            });
        registrar(out, "E3", "W=200", "recursiva_O(2^n)", n, rec, fExpon(n));

        Estatistica pd = medir(
            [&] { return pedidosMochila(n, 42); },
            [&](const std::vector<Pedido>& lista) {
                return static_cast<long long>(MochilaProgramacaoDinamica(lista, W).valorTotal);
            });
        registrar(out, "E3", "W=200", "pd_O(nW)", n, pd, static_cast<double>(n) * W);
    }

    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << caminhoCsv << "'\n"; return false; }
    std::cout << "Gravado em " << caminhoCsv << "\n";
    return true;
}

// E4: Mergesort O(n lg n) (Integrante C) x Ordenacao por Insercao O(n^2) (equipe).
// Usa 6 tamanhos dobrando: 1.000, 2.000, 4.000, 8.000, 16.000, 32.000.
bool benchmarkE4(const std::string& caminhoCsv) {
    std::ofstream out;
    if (!abrirCsv(caminhoCsv, out)) return false;
    constexpr int TAMANHOS_E4 = 6;
    std::cout << "E4: Mergesort O(n lg n) x InsertionSort O(n^2) (" << TAMANHOS_E4
              << " tamanhos x " << REPETICOES << " execucoes)\n";

    auto compData = [](const Pedido& a, const Pedido& b) {
        return a.data < b.data;
    };

    // Invariante: ao iniciar a iteracao i, os tamanhos 1000 * 2^0 .. 1000 * 2^(i-1)
    // ja foram medidos (5 repeticoes cada) e gravados no CSV.
    for (int i = 0; i < TAMANHOS_E4; ++i) {
        int n = 1000 << i;

        Estatistica ms = medir(
            [&] { return pedidosOrdenacao(n, 42); },
            [&](std::vector<Pedido>& lista) {
                MergeSort(lista, compData);
                return static_cast<long long>(lista[0].id);
            });
        registrar(out, "E4", "aleatorio", "mergesort_O(nlgn)", n, ms, fNLogN(n));

        Estatistica ins = medir(
            [&] { return pedidosOrdenacao(n, 42); },
            [&](std::vector<Pedido>& lista) {
                insertionSort(lista, compData);
                return static_cast<long long>(lista[0].id);
            });
        registrar(out, "E4", "aleatorio", "insertion_O(n2)", n, ins, fQuadr(n));
    }

    out.flush();
    if (!out) { std::cerr << "Erro ao gravar '" << caminhoCsv << "'\n"; return false; }
    std::cout << "Gravado em " << caminhoCsv << "\n";
    return true;
}

void menuBenchmark() {
    std::string linha;
    int opcao = -1;
    while (opcao != 0) {
        std::cout << "\n--- Benchmark (RF8) ---\n"
                  << "1) E1: Constroi-Max-Heap x insercoes\n"
                  << "2) E2: Union-Find (3 variantes)\n"
                  << "3) E3: Mochila recursiva x PD\n"
                  << "4) E4: Mergesort x ordenacao por insercao\n"
                  << "5) Rodar TODOS os experimentos (E1 a E4)\n"
                  << "0) Voltar\n> ";
        if (!std::getline(std::cin, linha)) return;
        try { opcao = std::stoi(linha); }
        catch (...) { std::cout << "Entrada invalida\n"; opcao = -1; continue; }

        switch (opcao) {
            case 1: benchmarkE1("resultados/e1_heap.csv"); break;
            case 2: benchmarkE2("resultados/e2_unionfind.csv"); break;
            case 3: benchmarkE3("resultados/e3_mochila.csv"); break;
            case 4: benchmarkE4("resultados/e4_ordenacao.csv"); break;
            case 5:
                benchmarkE1("resultados/e1_heap.csv");
                benchmarkE2("resultados/e2_unionfind.csv");
                benchmarkE3("resultados/e3_mochila.csv");
                benchmarkE4("resultados/e4_ordenacao.csv");
                break;
            case 0: break;
            default: std::cout << "Opcao inexistente\n";
        }
    }
}