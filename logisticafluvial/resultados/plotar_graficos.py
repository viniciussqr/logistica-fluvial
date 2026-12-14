#!/usr/bin/env python3
# graficos/gerar_graficos.py
# Le os CSVs do benchmark (resultados/*.csv) e grava os graficos em
# resultados/graficos/.
#
# Uso (de qualquer pasta):
#   python3 graficos/gerar_graficos.py
#   python3 graficos/gerar_graficos.py outra_pasta_de_resultados
#
# Para cada par (experimento, caso) gera DOIS graficos, como pede o enunciado:
#   1) <exp>_<caso>_tempo.png : tempo medio x n, com barras de erro (desvio),
#      em escala log-log;
#   2) <exp>_<caso>_razao.png : razao tempo/f(n) x n, um painel por variante
#      (cada variante tem a sua f(n)). Se a teoria vale, a curva tende a uma
#      constante.
#
# Colunas esperadas no CSV (as mesmas gravadas por Benchmark.cpp):
#   experimento,caso,variante,n,media_ms,desvio_ms,f_n,razao_ns
import csv
import os
import sys
from collections import OrderedDict

import matplotlib
matplotlib.use("Agg")  # sem janela: so grava arquivos (funciona sem interface grafica)
import matplotlib.pyplot as plt

# Execucoes por ponto. Deve ser igual a REPETICOES em src/Benchmark.cpp; so
# aparece na legenda dos graficos (o CSV nao guarda esse numero).
REPETICOES = 5

COLUNAS = ["experimento", "caso", "variante", "n", "media_ms", "desvio_ms", "f_n", "razao_ns"]


def ler_csv(caminho):
    """Le um CSV do benchmark e devolve uma lista de dicts com numeros convertidos."""
    linhas = []
    with open(caminho, newline="", encoding="utf-8") as f:
        leitor = csv.DictReader(f)
        faltando = [c for c in COLUNAS if c not in (leitor.fieldnames or [])]
        if faltando:
            raise ValueError("colunas ausentes em %s: %s" % (caminho, ", ".join(faltando)))
        for r in leitor:
            linhas.append({
                "experimento": r["experimento"],
                "caso": r["caso"],
                "variante": r["variante"],
                "n": int(r["n"]),
                "media_ms": float(r["media_ms"]),
                "desvio_ms": float(r["desvio_ms"]),
                "razao_ns": float(r["razao_ns"]),
            })
    return linhas


def agrupar(linhas):
    """Agrupa as linhas em {(experimento, caso): {variante: [linhas ordenadas por n]}}."""
    grupos = OrderedDict()
    for r in linhas:
        grupos.setdefault((r["experimento"], r["caso"]), OrderedDict()) \
              .setdefault(r["variante"], []).append(r)
    for variantes in grupos.values():
        for pontos in variantes.values():
            pontos.sort(key=lambda p: p["n"])
    return grupos


def grafico_tempo(exp, caso, variantes, saida):
    """Tempo medio x n, log-log, com barras de erro = desvio padrao amostral.

    Log-log porque as variantes diferem por ordens de grandeza (ex.: E2, onde o
    ingenuo leva segundos e as outras fracoes de milissegundo): em escala
    linear, as curvas menores ficariam coladas no zero. Alem disso, em log-log
    uma funcao n^k vira uma reta de inclinacao k.
    """
    fig, ax = plt.subplots(figsize=(7, 4.5))
    for variante, pontos in variantes.items():
        ns = [p["n"] for p in pontos]
        ax.errorbar(ns, [p["media_ms"] for p in pontos],
                    yerr=[p["desvio_ms"] for p in pontos],
                    marker="o", capsize=3, label=variante)
    ax.set_xscale("log", base=2)   # n dobra a cada passo: base 2 deixa os pontos equidistantes
    ax.set_yscale("log")
    ax.set_xlabel("n (tamanho da entrada)")
    ax.set_ylabel("tempo médio (ms)")
    ax.set_title("%s (%s): tempo × n" % (exp, caso.replace("_", " ")))
    ax.grid(True, which="both", alpha=0.3)
    ax.legend(title="média de %d execuções; barras = desvio" % REPETICOES, fontsize=8)
    fig.tight_layout()
    fig.savefig(saida, dpi=150)
    plt.close(fig)


def grafico_razao(exp, caso, variantes, saida):
    """Razao tempo/f(n) x n: um painel por variante (cada uma tem a sua f(n)).

    O eixo y comeca em 0 de proposito: assim uma curva "quase constante" parece
    constante, e uma que cresce ou cai de verdade aparece como tal (um eixo que
    nao comeca em zero exagera pequenas variacoes).
    """
    k = len(variantes)
    fig, eixos = plt.subplots(1, k, figsize=(4.2 * k, 4), squeeze=False)
    for ax, (variante, pontos) in zip(eixos[0], variantes.items()):
        ns = [p["n"] for p in pontos]
        ax.plot(ns, [p["razao_ns"] for p in pontos], marker="o")
        ax.set_xscale("log", base=2)
        ax.set_ylim(0, max(p["razao_ns"] for p in pontos) * 1.2)   # folga no topo
        ax.set_xlabel("n")
        ax.set_title(variante, fontsize=10)
        ax.grid(True, alpha=0.3)
    eixos[0][0].set_ylabel("tempo / f(n)  (ns por unidade de f)")
    fig.suptitle("%s (%s): razão tempo/f(n)" % (exp, caso.replace("_", " ")))
    fig.tight_layout()
    fig.savefig(saida, dpi=150)
    plt.close(fig)


def main():
    raiz = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # raiz do projeto
    pasta = sys.argv[1] if len(sys.argv) > 1 else os.path.join(raiz, "resultados")
    if not os.path.isdir(pasta):
        print("Pasta '%s' nao existe. Rode o benchmark (opcao 8 do app) primeiro." % pasta)
        return 1

    arquivos = sorted(f for f in os.listdir(pasta) if f.endswith(".csv"))
    if not arquivos:
        print("Nenhum CSV em '%s'. Rode o benchmark (opcao 8 do app) primeiro." % pasta)
        return 1

    saida_dir = os.path.join(pasta, "graficos")
    os.makedirs(saida_dir, exist_ok=True)

    linhas = []
    for nome in arquivos:
        try:
            linhas += ler_csv(os.path.join(pasta, nome))
        except (ValueError, KeyError) as erro:
            print("Ignorando %s: %s" % (nome, erro))

    for (exp, caso), variantes in agrupar(linhas).items():
        base = "%s_%s" % (exp, caso)
        grafico_tempo(exp, caso, variantes, os.path.join(saida_dir, base + "_tempo.png"))
        grafico_razao(exp, caso, variantes, os.path.join(saida_dir, base + "_razao.png"))
        print("gerado: %s_tempo.png e %s_razao.png" % (base, base))

    print("Graficos em %s" % saida_dir)
    return 0


if __name__ == "__main__":
    sys.exit(main())