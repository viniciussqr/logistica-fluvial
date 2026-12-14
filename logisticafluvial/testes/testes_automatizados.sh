#!/bin/bash
# Testa a leitura de arquivos e os requisitos funcionais via linha de comando:
#  - validos devem imprimir "OK: <n> portos, <m> rotas" com os numeros esperados
#  - invalidos devem imprimir "Erro:"
#  - RF2 (BFS), RF3 (DFS), RF6 (Mochila) e RF7 (Busca por data)
# Pode ser rodado de qualquer pasta.
cd "$(dirname "$0")/.." || exit 1

falhas=0

# Roda a opcao 1 do menu com o arquivo $1 e devolve a saida.
rodar() { printf '1\n%s\n0\n' "$1" | ./app; }

# Executa a opcao 6 (mochila)
rodar_rf6() {
    printf '6\n%s\n%s\n%s\n0\n' "$1" "$2" "$3" | ./app
}

# Executa a opcao 7 (busca por data)
rodar_rf7() {
    printf '7\n%s\n%s\n0\n' "$1" "$2" | ./app
}

testa_rf6() {
    arquivo="$1"
    capacidade="$2"
    algoritmo="$3"
    esperado="$4"
    nome="$5"

    saida=$(rodar_rf6 "$arquivo" "$capacidade" "$algoritmo")
    obtido=$(echo "$saida" | sed -n 's/.*Valor total: R$ *//p' | tail -n 1 | tr -d '\r')

    if [ "$obtido" = "$esperado" ]; then
        echo "OK    RF6 - $nome"
    else
        echo "FALHA RF6 - $nome (esperado: $esperado, obtido: ${obtido:-nao encontrado})"
        falhas=$((falhas + 1))
    fi
}

testa_rf7() {
    arquivo="$1"
    data="$2"
    esperado="$3"
    nome="$4"

    saida=$(rodar_rf7 "$arquivo" "$data")

    if [ "$esperado" -eq 0 ]; then
        if printf '%s\n' "$saida" | grep -q "Nenhum pedido encontrado"; then
            echo "OK    RF7 - $nome"
        else
            echo "FALHA RF7 - $nome"
            falhas=$((falhas + 1))
        fi
    else
        if printf '%s\n' "$saida" | grep -q "Pedidos encontrados: $esperado"; then
            echo "OK    RF7 - $nome"
        else
            echo "FALHA RF7 - $nome (esperava $esperado pedidos)"
            falhas=$((falhas + 1))
        fi
    fi
}

# Valido: $1 = arquivo, $2 = texto esperado (ex.: "6 portos, 7 rotas")
testa_valido() {
    if rodar "$1" | grep -q "OK: $2"; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperava 'OK: $2')"
        falhas=$((falhas + 1))
    fi
}

# Invalido: $1 = arquivo, $2 = trecho esperado da mensagem de erro
testa_invalido() {
    if rodar "$1" | grep -q "Erro:.*$2"; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperava erro contendo '$2')"
        falhas=$((falhas + 1))
    fi
}

echo "--- Validos (RF1) ---"
testa_valido dados/rede.txt                        "6 portos, 7 rotas"
testa_valido dados/testes/rede_desconexa.txt       "6 portos, 4 rotas"
testa_valido dados/testes/rede_porto_isolado.txt   "5 portos, 4 rotas"
testa_valido dados/testes/rede_ciclo.txt           "4 portos, 4 rotas"
testa_valido dados/testes/rede_sem_ciclo.txt       "4 portos, 4 rotas"
testa_valido dados/testes/rede_vazia.txt           "0 portos, 0 rotas"
testa_valido dados/testes/rede_um_porto.txt        "1 portos, 0 rotas"

echo "--- RF2 e RF3: BFS e DFS via menu ---"
if printf '1\ndados/rede.txt\n2\n1\n6\n0\n' | ./app | grep -Eq "Menor|trecho|Caminho"; then
    echo "OK    RF2 - BFS menor caminho via menu"
else
    echo "FALHA RF2 - BFS menor caminho via menu"
    falhas=$((falhas + 1))
fi

if printf '1\ndados/rede.txt\n3\n1\n0\n' | ./app | grep -Eq "DFS|Visita|Recursiva"; then
    echo "OK    RF3 - DFS via menu"
else
    echo "FALHA RF3 - DFS via menu"
    falhas=$((falhas + 1))
fi

echo "--- RF6: mochila ---"

# Contraexemplo do algoritmo guloso
testa_rf6 dados/testes/rf6/pedidos_mochila_guloso.txt 1000 2 3200 "guloso - contraexemplo"
testa_rf6 dados/testes/rf6/pedidos_mochila_guloso.txt 1000 3 4400 "recursivo - contraexemplo"
testa_rf6 dados/testes/rf6/pedidos_mochila_guloso.txt 1000 4 4400 "dinamico - contraexemplo"

# Todos os pedidos cabem na mochila
testa_rf6 dados/testes/rf6/todos_cabem.txt 100 2 280 "todos cabem - guloso"
testa_rf6 dados/testes/rf6/todos_cabem.txt 100 3 280 "todos cabem - recursivo"
testa_rf6 dados/testes/rf6/todos_cabem.txt 100 4 280 "todos cabem - dinamico"

# Nenhum pedido cabe na mochila
testa_rf6 dados/testes/rf6/nenhum_cabe.txt 5 2 0 "nenhum cabe - guloso"
testa_rf6 dados/testes/rf6/nenhum_cabe.txt 5 3 0 "nenhum cabe - recursivo"
testa_rf6 dados/testes/rf6/nenhum_cabe.txt 5 4 0 "nenhum cabe - dinamico"

# Capacidade exata
testa_rf6 dados/testes/rf6/capacidade_exata.txt 10 2 110 "capacidade exata - guloso"
testa_rf6 dados/testes/rf6/capacidade_exata.txt 10 3 110 "capacidade exata - recursivo"
testa_rf6 dados/testes/rf6/capacidade_exata.txt 10 4 110 "capacidade exata - dinamico"

# Melhor combinacao de pedidos
testa_rf6 dados/testes/rf6/melhor_combinacao.txt 10 2 30 "melhor combinacao - guloso"
testa_rf6 dados/testes/rf6/melhor_combinacao.txt 10 3 48 "melhor combinacao - recursivo"
testa_rf6 dados/testes/rf6/melhor_combinacao.txt 10 4 48 "melhor combinacao - dinamico"

# Empate na razao valor/peso
testa_rf6 dados/testes/rf6/empate_razao.txt 5 2 50 "empate de razao - guloso"
testa_rf6 dados/testes/rf6/empate_razao.txt 5 3 50 "empate de razao - recursivo"
testa_rf6 dados/testes/rf6/empate_razao.txt 5 4 50 "empate de razao - dinamico"

echo "--- RF7: busca por data ---"

# Datas desordenadas e repetidas
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-20 2 "datas desordenadas - duas ocorrencias"
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-25 2 "datas repetidas - duas ocorrencias"

# Busca nas extremidades
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-18 1 "primeira data"
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-30 1 "ultima data"

# Busca de datas intermediarias
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-22 1 "data intermediaria existente"
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-24 0 "data intermediaria inexistente"

# Datas fora do intervalo
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-11-17 0 "data anterior"
testa_rf7 dados/testes/rf7/datas_desordenadas.txt 2026-12-01 0 "data posterior"

# Casos especiais
testa_rf7 dados/testes/rf7/todos_mesma_data.txt 2026-11-20 4 "todos na mesma data"
testa_rf7 dados/testes/rf7/pedido_unico.txt 2026-11-20 1 "pedido unico"
testa_rf7 dados/testes/rf7/pedidos_vazio.txt 2026-11-20 0 "arquivo vazio"

echo "--- Invalidos ---"
I=dados/testes/invalidos
testa_invalido $I/rede_cabecalho_ruim.txt      "cabecalho"
testa_invalido $I/rede_campo_texto.txt         "rota deve ter"
testa_invalido $I/rede_id_repetido.txt         "repetido"
testa_invalido $I/rede_m_maior.txt             "esperava 9 rotas"
testa_invalido $I/rede_m_menor.txt             "alem das 5 rotas"
testa_invalido $I/rede_porto_inexistente.txt   "porto inexistente"
testa_invalido $I/rede_tipo_x.txt              "tipo deve ser D ou N"
testa_invalido $I/arquivo_vazio.txt            "arquivo vazio"
testa_invalido dados/nao_existe.txt            "nao foi possivel abrir"

echo
if [ "$falhas" -eq 0 ]; then
    echo "Todos os testes passaram."
else
    echo "$falhas teste(s) falharam."
    exit 1
fi