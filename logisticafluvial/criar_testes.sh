#!/bin/bash
# Cria os arquivos de teste em dados/testes/. Rode da raiz do projeto:
#   bash criar_testes.sh
# Pode ser rodado de novo a qualquer momento: ele recria tudo do zero.

set -e   # aborta no primeiro comando que falhar

mkdir -p dados/testes/invalidos
cd dados/testes

# O 'EOF' entre aspas faz o shell NAO interpretar nada dentro do bloco
# (o texto vai literalmente para o arquivo).

# ---------- REDES VALIDAS ----------

# Duas componentes: {0,1,2} e {3,4,5}.
# Testa: Kruskal com floresta, DFS com componentes conexos.
cat > rede_desconexa.txt << 'EOF'
6 4
0 A
1 B
2 C
3 D
4 E
5 F
0 1 10 1 100 N
1 2 20 2 200 N
3 4 30 3 300 N
4 5 40 4 400 N
EOF

# Porto 4 sem nenhuma rota. Testa: grau 0, BFS sem caminho, componente isolada.
cat > rede_porto_isolado.txt << 'EOF'
5 4
0 A
1 B
2 C
3 D
4 Isolado
0 1 10 1 100 N
1 2 20 2 200 N
2 3 30 3 300 N
0 3 50 5 500 N
EOF

# Ciclo dirigido 0 -> 1 -> 2 -> 0 (o porto 3 pendura no ciclo).
# Testa: deteccao de ciclo na DFS.
cat > rede_ciclo.txt << 'EOF'
4 4
0 A
1 B
2 C
3 D
0 1 10 1 100 D
1 2 10 1 100 D
2 0 10 1 100 D
2 3 10 1 100 D
EOF

# Dirigida SEM ciclo (losango). Testa: DFS NAO pode acusar ciclo aqui,
# mesmo com dois caminhos diferentes chegando ao porto 3.
cat > rede_sem_ciclo.txt << 'EOF'
4 4
0 A
1 B
2 C
3 D
0 1 10 1 100 D
0 2 10 1 100 D
1 3 10 1 100 D
2 3 10 1 100 D
EOF

# Casos-limite: grafo vazio e grafo com um unico porto.
echo "0 0" > rede_vazia.txt
printf '1 0\n0 Manaus\n' > rede_um_porto.txt

# ---------- PEDIDOS VALIDOS ----------

# Mesma data (3 pedidos em 2026-11-20) e mesma urgencia (3).
# Testa: desempate do heap, busca binaria listando todas as ocorrencias.
cat > rf6/pedidos_empate.txt << 'EOF'
6
1 ClienteA 2026-11-20 100 500 3
2 ClienteB 2026-11-20 200 600 3
3 ClienteC 2026-11-20 300 700 3
4 ClienteD 2026-11-18 150 900 5
5 ClienteE 2026-11-25 400 800 5
6 ClienteF 2026-11-25 500 100 1
EOF


# ---------- TESTES ESPECIFICOS RF6 ----------

mkdir -p rf6


# Contraexemplo do guloso valor/peso na mochila 0/1 (use capacidade 50).
# Razoes valor/peso: A=6, B=5, C=4.
#   Guloso: pega A (peso 10) e B (peso 20) = valor 160.
#   Otimo : pega B e C (peso 50)           = valor 220.
cat > rf6/pedidos_mochila_guloso.txt << 'EOF'
3
1 ItemA 2026-01-10 200 1200 3
2 ItemB 2026-01-11 400 2000 3
3 ItemC 2026-01-12 600 2400 3
EOF

# Lista de pedidos vazia (k = 0).
echo "0" > pedidos_vazio.txt

# Todos os pedidos cabem na capacidade de 100 kg.
cat > rf6/todos_cabem.txt << 'EOF'
3
1 PedidoA 2026-11-20 10 60 3
2 PedidoB 2026-11-21 20 100 3
3 PedidoC 2026-11-22 30 120 3
EOF

# Nenhum pedido cabe na capacidade de 5 kg.
cat > rf6/nenhum_cabe.txt << 'EOF'
3
1 PedidoA 2026-11-20 10 60 3
2 PedidoB 2026-11-21 20 100 3
3 PedidoC 2026-11-22 30 120 3
EOF

# A soma dos pesos corresponde exatamente à capacidade.
cat > rf6/capacidade_exata.txt << 'EOF'
2
1 PedidoA 2026-11-20 4 40 3
2 PedidoB 2026-11-21 6 70 3
EOF

# A melhor combinação é B + C, e não o pedido A.
cat > rf6/melhor_combinacao.txt << 'EOF'
3
1 PedidoA 2026-11-20 6 30 3
2 PedidoB 2026-11-21 5 24 3
3 PedidoC 2026-11-22 5 24 3
EOF

# Empate na razão valor/peso.
cat > rf6/empate_razao.txt << 'EOF'
2
1 PedidoA 2026-11-20 5 50 3
2 PedidoB 2026-11-21 5 50 3
EOF

# ---------- TESTES ESPECIFICOS RF7 ----------
mkdir -p rf7

# Datas desordenadas e pedidos com datas repetidas
cat > rf7/datas_desordenadas.txt << 'EOF'
7
1 ClienteA 2026-11-25 100 500 3
2 ClienteB 2026-11-20 200 600 3
3 ClienteC 2026-11-30 300 700 3
4 ClienteD 2026-11-20 150 900 5
5 ClienteE 2026-11-18 400 800 5
6 ClienteF 2026-11-25 500 100 1
7 ClienteG 2026-11-22 250 400 2
EOF

# Todos os pedidos possuem a mesma data
cat > rf7/todos_mesma_data.txt << 'EOF'
4
1 ClienteA 2026-11-20 100 500 3
2 ClienteB 2026-11-20 200 600 3
3 ClienteC 2026-11-20 300 700 3
4 ClienteD 2026-11-20 400 800 5
EOF

# Arquivo com apenas um pedido
cat > rf7/pedido_unico.txt << 'EOF'
1
1 ClienteA 2026-11-20 100 500 3
EOF

# Arquivo sem pedidos
echo "0" > rf7/pedidos_vazio.txt

# ---------- ARQUIVOS INVALIDOS ----------
# Cada um deve gerar uma mensagem de erro clara, sem travar o programa.
cd invalidos

# Base: copia do exemplo do PDF com o cabecalho errado (diz 9 rotas, ha 7).
# Os demais invalidos derivam deste com 'sed' (substitui uma linha especifica).
cat > rede_m_maior.txt << 'EOF'
6 9
0 Manaus
1 Manacapuru
2 Coari
3 Tefe
4 Parintins
5 Itacoatiara
0 1 84 4 1200 N
1 2 280 14 3500 N
2 3 160 9 2100 N
0 5 270 10 3000 N
5 4 200 9 2600 N
3 2 160 7 1900 D
0 4 420 18 5200 N
EOF

# m menor que o numero de rotas (diz 5, ha 7): sobram linhas.
sed 's/^6 9$/6 5/' rede_m_maior.txt > rede_m_menor.txt

# Os proximos arquivos trocam UMA linha por uma errada e corrigem o
# cabecalho de volta para 7 (segundo sed), isolando um unico defeito.

# rota para o porto 9, que nao existe
sed 's/^0 5 270 10 3000 N$/0 9 270 10 3000 N/' rede_m_maior.txt | sed 's/^6 9$/6 7/' > rede_porto_inexistente.txt

# tipo 'X' em vez de D/N
sed 's/^0 5 270 10 3000 N$/0 5 270 10 3000 X/' rede_m_maior.txt | sed 's/^6 9$/6 7/' > rede_tipo_x.txt

# texto onde devia ser numero (km = abc)
sed 's/^0 1 84 4 1200 N$/0 1 abc 4 1200 N/' rede_m_maior.txt | sed 's/^6 9$/6 7/' > rede_campo_texto.txt

# id de porto repetido (dois portos com id 0)
sed 's/^1 Manacapuru$/0 Manacapuru/' rede_m_maior.txt | sed 's/^6 9$/6 7/' > rede_id_repetido.txt

# cabecalho que nao e numero, e arquivo totalmente vazio
echo "seis sete" > rede_cabecalho_ruim.txt
: > arquivo_vazio.txt     # ':' nao faz nada; o '>' cria o arquivo com 0 bytes

# Pedidos invalidos (printf interpreta \n como quebra de linha)
printf '1\n1 Cliente 2026-11-20 100 500 7\n'  > pedidos_urgencia_7.txt     # urgencia fora de 1..5
printf '1\n1 Cliente 2026-13-40 100 500 3\n' > pedidos_data_invalida.txt   # mes 13, dia 40
printf '2\n1 Cliente 2026-11-20 100 500 3\n' > pedidos_faltando.txt        # diz 2, ha 1
printf '1\n1 Cliente 2026-11-20 100 500\n'   > pedidos_campo_faltando.txt  # falta a urgencia

echo "Arquivos de teste criados em dados/testes/"
