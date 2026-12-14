# Define o compilador C++ a ser utilizado
CXX      = g++

# Flags de compilação:
# -std=c++17 : usa o padrão C++17
# -Wall      : ativa os avisos (warnings) mais comuns
# -Wextra    : ativa avisos extras importantes
# -O2        : nível 2 de otimização de desempenho do código
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# -MMD -MP : faz o compilador gerar, junto de cada .o, um arquivo .d com a lista
# de headers que aquele .cpp inclui. Assim, quando alguém altera um .h, o Make
# recompila os .cpp que dependem dele (sem isso, o .o antigo seria reaproveitado).
DEPFLAGS = -MMD -MP

# Diretório onde estão os arquivos-fonte (.cpp)
SRC_DIR  = src

# Busca automaticamente todos os arquivos .cpp dentro da pasta src/
ALL_SRCS = $(wildcard $(SRC_DIR)/*.cpp)

# Filtra a lista anterior removendo main.cpp e gerador.cpp,
# deixando apenas os arquivos auxiliares/bibliotecas compartilhadas
LIB_SRCS = $(filter-out $(SRC_DIR)/main.cpp $(SRC_DIR)/gerador.cpp, $(ALL_SRCS))

# Gera a lista de arquivos-objeto (.o) correspondentes aos arquivos em LIB_SRCS
LIB_OBJS = $(LIB_SRCS:.cpp=.o)

# Testes unitários: todo arquivo testes/teste_*.cpp (cada um tem o seu main)
TEST_SRCS = $(wildcard testes/teste_*.cpp)

# Regra padrão executada ao rodar apenas 'make' no terminal:
# compila os dois executáveis ('app' e 'gerador')
all: app gerador

# Regra para gerar o executável 'app' linkando main.o com os objetos auxiliares
# $@ = nome do alvo ('app')
# $^ = todas as dependências (src/main.o e os arquivos de LIB_OBJS)
app: $(SRC_DIR)/main.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Regra para gerar o executável 'gerador' a partir de gerador.o
gerador: $(SRC_DIR)/gerador.o
	$(CXX) $(CXXFLAGS) -o $@ $^

# Regra genérica (padrão) que ensina o Make a compilar qualquer .cpp em um .o
# -c = apenas compila (não faz a linkagem final)
# $< = primeira dependência (o arquivo .cpp correspondente)
# $@ = alvo gerado (o arquivo .o correspondente)
$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# 'make teste': compila e roda cada teste unitário e, no fim, o script
# testes/testes_automatizados.sh (leitura de arquivos e menu).
# Cada teste é linkado com todos os módulos de src/ (LIB_OBJS), então um
# integrante novo não precisa mexer aqui: basta criar testes/teste_<nome>.cpp.
# O 'make' para no primeiro teste que falhar (exit 1).
teste: app
	@for t in $(TEST_SRCS); do \
		bin=testes/.bin_$$(basename $$t .cpp); \
		echo "== $$t"; \
		$(CXX) $(CXXFLAGS) $$t $(LIB_OBJS) -o $$bin || exit 1; \
		./$$bin || { rm -f $$bin; exit 1; }; \
		rm -f $$bin; \
	done
	@bash testes/testes_automatizados.sh

# Regra para limpar os arquivos compilados (.o, .d) e os executáveis gerados
clean:
	rm -f $(SRC_DIR)/*.o $(SRC_DIR)/*.d app gerador testes/.bin_*

# Declara que 'all', 'clean' e 'teste' são nomes de comandos e não arquivos reais,
# evitando conflitos caso exista algum arquivo com esses nomes na pasta
.PHONY: all clean teste

# Inclui os .d gerados (o '-' ignora o erro se ainda não existirem)
-include $(wildcard $(SRC_DIR)/*.d)