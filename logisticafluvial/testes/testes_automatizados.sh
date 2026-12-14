#!/bin/bash
# Testa a leitura de arquivos nos dois sentidos:
#  - validos devem imprimir "OK: <n> portos, <m> rotas" com os numeros esperados
#  - invalidos devem imprimir "Erro:"
# Pode ser rodado de qualquer pasta.
cd "$(dirname "$0")/.." || exit 1

falhas=0

# Roda a opcao 1 do menu com o arquivo $1 e devolve a saida.
rodar() { printf '1\n%s\n0\n' "$1" | ./app; }
# Executa a opcao 6 (mochila)
rodar_rf6() {
    printf '6\n%s\n%s\n%s\n0\n' "$1" "$2" "$3" | ./app
}
rodar_rf7() {
    printf '7\n%s\n%s\n0\n' "$1" "$2" | ./app
}

testa_rf6() {
    arquivo="$1"
    capacidade="$2"
    opcao="$3"
    esperado="$4"
    nome="$5"

    saida=$(rodar_rf6 "$arquivo" "$capacidade" "$opcao")

    if printf '%s\n' "$saida" | grep -Fq "Valor total: R$ $esperado"; then
        echo "OK    RF6 - $nome"
    else
        echo "FALHA RF6 - $nome (esperava valor R$ $esperado)"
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

echo "--- validos ---"
testa_valido dados/rede.txt                        "6 portos, 7 rotas"
testa_valido dados/testes/rede_desconexa.txt       "6 portos, 4 rotas"
testa_valido dados/testes/rede_porto_isolado.txt   "5 portos, 4 rotas"
testa_valido dados/testes/rede_ciclo.txt           "4 portos, 4 rotas"
testa_valido dados/testes/rede_sem_ciclo.txt       "4 portos, 4 rotas"
testa_valido dados/testes/rede_vazia.txt           "0 portos, 0 rotas"
testa_valido dados/testes/rede_um_porto.txt        "1 portos, 0 rotas"

echo "--- RF6: mochila ---"
testa_rf6 dados/testes/pedidos_mochila_guloso.txt 1000 2 3200 "guloso"
testa_rf6 dados/testes/pedidos_mochila_guloso.txt 1000 3 4400 "recursivo"
testa_rf6 dados/testes/pedidos_mochila_guloso.txt 1000 4 4400 "dinamico"

echo "--- RF7: busca por data ---"
testa_rf7 dados/testes/pedidos_empate.txt 2026-11-20 3 "tres pedidos na mesma data"
testa_rf7 dados/testes/pedidos_empate.txt 2026-11-25 2 "dois pedidos na mesma data"
testa_rf7 dados/testes/pedidos_empate.txt 2026-11-30 0 "data inexistente"
testa_rf7 dados/testes/pedidos_vazio.txt 2026-11-20 0 "arquivo vazio"

echo "--- invalidos ---"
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
