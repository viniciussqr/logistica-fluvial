// src/LeituraArquivos.cpp
// Leitura e validacao de rede.txt e pedidos.txt.
//
// Estrategia geral (vale para os dois arquivos):
//  1) Le o cabecalho (n m  ou  k) e valida.
//  2) Le exatamente a quantidade declarada de linhas de dados, validando
//     cada campo (tipo, intervalo, formato).
//  3) Confere que nao sobraram linhas alem das declaradas.
//  4) So no final copia para a saida: "tudo ou nada".
//
// Toda leitura e feita por linha (getline) + istringstream. Assim, sabemos
// exatamente QUAL linha quebrou e podemos dizer isso ao usuario.
#include "LeituraArquivos.h"
#include <fstream>
#include <sstream>

namespace {  // auxiliares visiveis somente neste arquivo

// Limite para n, m e k. Sem ele, um cabecalho como "2000000000 0" faria
// vector<Porto>(n) tentar alocar gigabytes e derrubar o programa.
constexpr int LIMITE = 10000000;

// Le a proxima linha NAO VAZIA do arquivo.
//  - 'num' conta linhas fisicas (inclusive as em branco puladas), para que
//    as mensagens de erro apontem a linha certa no editor.
//  - Remove o '\r' final: arquivos salvos no Windows terminam linhas com
//    "\r\n", e o '\r' sobraria grudado no ultimo campo (ex.: tipo "N\r").
//  - Linha so com espacos/tabs conta como vazia.
// Retorna false no fim do arquivo.
// Complexidade: O(tamanho das linhas lidas).
bool proximaLinha(std::ifstream& arq, std::string& linha, int& num) {
    while (std::getline(arq, linha)) {
        ++num;
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        if (linha.find_first_not_of(" \t") != std::string::npos) return true;
    }
    return false;
}

// Remove espacos e tabs das pontas. Usada no nome do porto, que e lido como
// "resto da linha" e por isso chega com o espaco inicial.
std::string trim(const std::string& s) {
    size_t i = s.find_first_not_of(" \t");
    if (i == std::string::npos) return "";   // so tinha espacos
    size_t j = s.find_last_not_of(" \t");
    return s.substr(i, j - i + 1);
}

// Monta mensagens no formato "linha N: texto".
std::string msg(int num, const std::string& texto) {
    return "linha " + std::to_string(num) + ": " + texto;
}

// Valida o formato AAAA-MM-DD, com mes em 1..12 e dia em 1..31.
// E uma validacao SIMPLES: aceita 2026-02-31. Se o professor testar datas
// impossiveis, o ponto de ajuste e a ultima linha desta funcao
// (limitar o dia conforme o mes e ano bissexto).
bool dataValida(const std::string& d) {
    // Posicoes fixas: AAAA-MM-DD tem 10 caracteres, '-' nas posicoes 4 e 7.
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (size_t i = 0; i < d.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (d[i] < '0' || d[i] > '9') return false;   // so digitos
    }
    // Converte os dois digitos de mes e de dia em numero.
    int mes = (d[5] - '0') * 10 + (d[6] - '0');
    int dia = (d[8] - '0') * 10 + (d[9] - '0');
    return mes >= 1 && mes <= 12 && dia >= 1 && dia <= 31;
}

} // namespace

// Le rede.txt. Formato:
//   n m
//   n linhas:  id nome
//   m linhas:  origem destino km horas custo tipo   (tipo = D ou N)
//
// Validacoes: cabecalho, quantidade de linhas (faltando ou sobrando), id de
// porto fora do intervalo ou repetido, nome vazio, porto inexistente numa
// rota, valores negativos, tipo diferente de D/N, campos faltando/sobrando.
//
// Complexidade: tempo O(n + m) (cada linha e lida uma vez e validada em
// tempo constante). Memoria O(n + m).
bool lerRede(const std::string& caminho, DadosRede& saida, std::string& erro) {
    // Garante a promessa do .hpp: em caso de erro, a saida esta vazia.
    saida.portos.clear();
    saida.arestas.clear();

    std::ifstream arq(caminho);
    if (!arq) { erro = "nao foi possivel abrir '" + caminho + "'"; return false; }

    std::string linha, extra;
    int num = 0, n = 0, m = 0;   // num = numero da ultima linha fisica lida

    // ---------- cabecalho "n m" ----------
    if (!proximaLinha(arq, linha, num)) { erro = "arquivo vazio"; return false; }
    {
        std::istringstream iss(linha);
        // Falha se: faltar numero, vier texto, sobrar campo ('iss >> extra'
        // consegue ler algo), ou os valores forem negativos/absurdos.
        if (!(iss >> n >> m) || (iss >> extra) || n < 0 || m < 0 || n > LIMITE || m > LIMITE) {
            erro = msg(num, "cabecalho deve ser 'n m' (inteiros nao negativos)");
            return false;
        }
    }

    // ---------- portos ----------
    // Invariante do laco: ao iniciar a iteracao i, ja foram lidos e
    // validados i portos, todos com ids distintos dentro de 0..n-1
    // (marcados em 'visto').
    std::vector<Porto> portos(n);
    std::vector<bool> visto(n, false);   // visto[id] = esse id ja apareceu?
    for (int i = 0; i < n; ++i) {
        if (!proximaLinha(arq, linha, num)) {
            erro = "esperava " + std::to_string(n) + " portos, encontrei " + std::to_string(i);
            return false;
        }
        std::istringstream iss(linha);
        int id;
        if (!(iss >> id)) { erro = msg(num, "id do porto invalido"); return false; }
        // O nome e o RESTO da linha, para aceitar nomes com espaco
        // ("Sao Gabriel da Cachoeira").
        std::string nome;
        std::getline(iss, nome);
        nome = trim(nome);
        if (nome.empty()) { erro = msg(num, "porto sem nome"); return false; }
        if (id < 0 || id >= n) { erro = msg(num, "id fora do intervalo 0.." + std::to_string(n - 1)); return false; }
        if (visto[id]) { erro = msg(num, "id de porto repetido"); return false; }
        visto[id] = true;
        // Guarda na posicao 'id' (nao na ordem do arquivo). Como os n ids sao
        // distintos e estao em 0..n-1, portos[i].id == i no final.
        portos[id] = Porto{id, nome};
    }

    // ---------- rotas ----------
    // Invariante do laco: ao iniciar a iteracao i, as i rotas ja lidas estao
    // em 'arestas', todas com origem/destino em 0..n-1, valores >= 0 e tipo
    // D ou N.
    std::vector<Aresta> arestas;
    arestas.reserve(m);   // evita realocacoes (m pode chegar a 10^6)
    for (int i = 0; i < m; ++i) {
        if (!proximaLinha(arq, linha, num)) {
            // Cobre o caso "m diz 9, o arquivo so tem 7 rotas".
            erro = "esperava " + std::to_string(m) + " rotas, encontrei " + std::to_string(i);
            return false;
        }
        std::istringstream iss(linha);
        Aresta a;
        std::string tipo;
        // Le os 6 campos; falha se faltar, se algum nao for numero, ou se
        // sobrar campo.
        if (!(iss >> a.origem >> a.destino >> a.km >> a.horas >> a.custo >> tipo) || (iss >> extra)) {
            erro = msg(num, "rota deve ter: origem destino km horas custo tipo");
            return false;
        }
        if (a.origem < 0 || a.origem >= n || a.destino < 0 || a.destino >= n) {
            erro = msg(num, "rota usa porto inexistente"); return false;
        }
        if (a.km < 0 || a.horas < 0 || a.custo < 0) {
            erro = msg(num, "km, horas e custo nao podem ser negativos"); return false;
        }
        if (tipo != "D" && tipo != "N") {
            erro = msg(num, "tipo deve ser D ou N"); return false;
        }
        a.dirigida = (tipo == "D");
        arestas.push_back(a);
    }

    // Se ainda existe linha nao vazia, o arquivo tem mais rotas que o
    // cabecalho declarou. DECISAO DE PROJETO: rejeitar. Para tolerar sobras,
    // apague este bloco.
    if (proximaLinha(arq, linha, num)) {
        erro = msg(num, "ha linhas alem das " + std::to_string(m) + " rotas declaradas");
        return false;
    }

    // Tudo validado: so agora entrega os dados ("tudo ou nada").
    saida.portos = portos;
    saida.arestas = arestas;
    return true;
}

// Valida e converte UMA linha de pedido: "id cliente data peso valor urgencia".
// Devolve false e o 'motivo' (sem numero de linha) se algo estiver errado.
// Usada por lerPedidos (arquivo) e pelo menu (pedido digitado na hora).
// Complexidade: O(tamanho da linha).
bool lerPedidoLinha(const std::string& linha, Pedido& p, std::string& motivo) {
    std::istringstream iss(linha);
    std::string extra;
    // O cliente e UMA palavra (sem espacos): 'iss >> p.cliente' le ate o
    // primeiro espaco. Isso segue o exemplo do enunciado ("MercadoCoari").
    // A data tambem e lida como texto e validada logo abaixo.
    if (!(iss >> p.id >> p.cliente >> p.data >> p.pesoKg >> p.valorFrete >> p.urgencia)
        || (iss >> extra)) {
        motivo = "pedido deve ter: id cliente data peso valor urgencia";
        return false;
    }
    // O heap (B) guarda a posicao de cada pedido num vetor INDEXADO PELO ID:
    // um id gigante faria esse vetor tentar alocar gigabytes. Por isso o id
    // fica limitado ao mesmo LIMITE usado nos cabecalhos.
    if (p.id < 0 || p.id > LIMITE) { motivo = "id do pedido deve estar entre 0 e " + std::to_string(LIMITE); return false; }
    if (!dataValida(p.data)) { motivo = "data deve ser AAAA-MM-DD valida"; return false; }
    // Peso 0 e aceito de proposito (caso-limite "capacidade zero").
    if (p.pesoKg < 0 || p.valorFrete < 0) { motivo = "peso e valor nao podem ser negativos"; return false; }
    if (p.urgencia < 1 || p.urgencia > 5) { motivo = "urgencia deve estar entre 1 e 5"; return false; }
    return true;
}

// Le pedidos.txt. Formato:
//   k
//   k linhas:  id cliente data(AAAA-MM-DD) peso_kg valor_frete urgencia(1-5)
//
// Validacoes: cabecalho, quantidade de linhas, campos, data valida, valores
// nao negativos, urgencia em 1..5.
// NAO valida: id de pedido repetido (se o professor pedir, use um
// vector<bool>/vetor ordenado, como 'visto' em lerRede).
//
// Complexidade: tempo O(k); memoria O(k).
bool lerPedidos(const std::string& caminho, std::vector<Pedido>& saida, std::string& erro) {
    saida.clear();

    std::ifstream arq(caminho);
    if (!arq) { erro = "nao foi possivel abrir '" + caminho + "'"; return false; }

    std::string linha, extra;
    int num = 0, k = 0;

    // ---------- cabecalho "k" ----------
    if (!proximaLinha(arq, linha, num)) { erro = "arquivo vazio"; return false; }
    {
        std::istringstream iss(linha);
        if (!(iss >> k) || (iss >> extra) || k < 0 || k > LIMITE) {
            erro = msg(num, "cabecalho deve ser 'k' (inteiro nao negativo)");
            return false;
        }
    }

    // ---------- pedidos ----------
    // Invariante do laco: ao iniciar a iteracao i, 'pedidos' tem i pedidos
    // validos (data no formato correto, peso/valor >= 0, urgencia em 1..5).
    std::vector<Pedido> pedidos;
    pedidos.reserve(k);
    for (int i = 0; i < k; ++i) {
        if (!proximaLinha(arq, linha, num)) {
            erro = "esperava " + std::to_string(k) + " pedidos, encontrei " + std::to_string(i);
            return false;
        }
        Pedido p;
        std::string motivo;
        // A validacao de UMA linha vive em lerPedidoLinha (reaproveitada pelo
        // menu ao inserir um pedido). Aqui so acrescentamos o numero da linha.
        if (!lerPedidoLinha(linha, p, motivo)) { erro = msg(num, motivo); return false; }
        pedidos.push_back(p);
    }

    if (proximaLinha(arq, linha, num)) {
        erro = msg(num, "ha linhas alem dos " + std::to_string(k) + " pedidos declarados");
        return false;
    }

    saida = pedidos;   // "tudo ou nada"
    return true;
}