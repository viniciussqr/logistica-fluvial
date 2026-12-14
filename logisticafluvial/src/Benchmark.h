// src/Benchmark.h
// RF8: experimentos de desempenho (E1 a E4) com saida em CSV.
//  E1: Constroi-Max-Heap  x  n insercoes sucessivas
//  E2: Union-Find ingenuo x rank x rank + path compression
//  E3: mochila recursiva x PD
//  E4: Mergesort x ordenacao por insercao
#ifndef Benchmark_h
#define Benchmark_h

#include <string>

// Cada funcao roda o experimento e grava o CSV em 'caminhoCsv'.
// Retorna false se nao conseguir gravar o arquivo.
bool benchmarkE1(const std::string& caminhoCsv);
bool benchmarkE2(const std::string& caminhoCsv);
bool benchmarkE3(const std::string& caminhoCsv);
bool benchmarkE4(const std::string& caminhoCsv);

// Submenu da opcao 8 do menu principal.
void menuBenchmark();

#endif 