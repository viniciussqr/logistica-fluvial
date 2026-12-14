//
// Created by amarildochagasjr on 12/12/26.
//

#ifndef Tipos_h
#define Tipos_h

#include <string>

struct Porto {
    int id;
    std::string nome;
};

struct Aresta {
    int origem;
    int destino;
    int km;
    int horas;
    int custo;       // R$ inteiros; int cabe até ~2 bilhões
    bool dirigida;   // true = D, false = N
};

struct Pedido {
    int id;
    std::string cliente;
    std::string data;   // "AAAA-MM-DD": comparar strings == comparar datas
    int pesoKg;
    int valorFrete;
    int urgencia;       // 1 a 5
};

#endif 