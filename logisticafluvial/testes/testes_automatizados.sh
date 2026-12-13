#!/bin/bash
# Testa a leitura de arquivos nos dois sentidos:
#  - validos devem imprimir "OK: <n> portos, <m> rotas" com os numeros esperados
#  - invalidos devem imprimir "Erro:"
# Pode ser rodado de qualquer pasta.
cd "$(dirname "$0")/.." || exit 1

falhas=0

# Roda a opcao 1 do menu com o arquivo $1 e devolve a saida.
rodar() { printf '1\n%s\n0\n' "$1" | ./app; }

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
