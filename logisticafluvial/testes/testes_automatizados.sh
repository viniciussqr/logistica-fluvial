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

# Roda a opcao 5 (pedidos) com o arquivo $1 e entra no submenu; os dois '0'
# finais saem do submenu e do menu principal. Se o arquivo for invalido, o
# submenu nem abre e o primeiro '0' ja encerra o programa.
rodar_pedidos() { printf '5\n%s\n0\n0\n' "$1" | ./app; }

# Roda a opcao 5 e depois executa os comandos do submenu em $2 (um por linha,
# separados por \n). Ex.: "1" = relatorio; "3\n1" = atender e depois relatorio.
rodar_fila() { printf '5\n%s\n%b\n0\n0\n' "$1" "$2" | ./app; }

# Extrai, na ordem, os ids das linhas numeradas do relatorio ("1. #102 ...").
# Devolve algo como "#102 #101 #103 ".
ordem() { grep -E '^[0-9]+\. #' | grep -o '#[0-9]*' | tr '\n' ' '; }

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

# ---------- pedidos ----------
testa_pedidos_valido() {
    if rodar_pedidos "$1" | grep -q "OK: $2"; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperava 'OK: $2')"
        falhas=$((falhas + 1))
    fi
}
testa_pedidos_invalido() {
    if rodar_pedidos "$1" | grep -q "Erro:.*$2"; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperava erro contendo '$2')"
        falhas=$((falhas + 1))
    fi
}

echo "--- pedidos validos ---"
testa_pedidos_valido dados/pedidos.txt                  "3 pedidos"
testa_pedidos_valido dados/testes/pedidos_empate.txt    "6 pedidos"
testa_pedidos_valido dados/testes/pedidos_vazio.txt     "0 pedidos"

echo "--- pedidos invalidos ---"
testa_pedidos_invalido $I/pedidos_urgencia_7.txt        "urgencia deve estar entre 1 e 5"
testa_pedidos_invalido $I/pedidos_data_invalida.txt     "data deve ser"
testa_pedidos_invalido $I/pedidos_faltando.txt          "esperava 2 pedidos"
testa_pedidos_invalido $I/pedidos_campo_faltando.txt    "pedido deve ter"

# ---------- RF5: fila por urgencia (submenu da opcao 5) ----------
# Compara a ORDEM dos ids no relatorio com a esperada.
#   $1 = descricao, $2 = arquivo, $3 = comandos do submenu, $4 = ordem esperada
testa_ordem() {
    local obtido
    obtido=$(rodar_fila "$2" "$3" | ordem)
    if [ "$obtido" = "$4" ]; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperava '$4' mas veio '$obtido')"
        falhas=$((falhas + 1))
    fi
}

echo "--- RF5 (heap) ---"
P=dados/pedidos.txt     # 101 urg 4 | 102 urg 5 | 103 urg 2
testa_ordem "relatorio ordenado por urgencia"   $P "1"                      "#102 #101 #103 "
testa_ordem "atender remove o de maior prioridade" $P "3\n1"               "#101 #103 "
testa_ordem "alterar urgencia reordena"         $P "4\n103\n5\n1"          "#102 #103 #101 "
testa_ordem "inserir (empate: data mais antiga)" $P "5\n200 ClienteX 2026-01-01 10 10 5\n1" "#200 #102 #101 #103 "

# Empate de urgencia e de data: nao ha ordem definida entre 1, 2 e 3, entao
# so conferimos o que o enunciado determina: urgencia 5 primeiro (data mais
# antiga antes), urgencia 1 por ultimo.
obtido=$(rodar_fila dados/testes/pedidos_empate.txt "1" | ordem)
if [[ "$obtido" == "#4 #5 "* && "$obtido" == *" #6 " ]]; then
    echo "OK    empates (urgencia 5 primeiro, 1 por ultimo)"
else
    echo "FALHA empates (veio '$obtido')"
    falhas=$((falhas + 1))
fi

# Id repetido na insercao deve ser recusado.
if rodar_fila $P "5\n101 Outro 2026-01-01 10 10 5" | grep -q "ja existe um pedido 101"; then
    echo "OK    inserir id repetido e recusado"
else
    echo "FALHA inserir id repetido nao foi recusado"
    falhas=$((falhas + 1))
fi

echo
if [ "$falhas" -eq 0 ]; then
    echo "Todos os testes passaram."
else
    echo "$falhas teste(s) falharam."
    exit 1
fi