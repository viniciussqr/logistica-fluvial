# Define o compilador C++ a ser utilizado
CXX      = g++

# Flags de compilação:
# -std=c++17 : usa o padrão C++17
# -Wall      : ativa os avisos (warnings) mais comuns
# -Wextra    : ativa avisos extras importantes
# -O2        : nível 2 de otimização de desempenho do código
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Diretório onde estão os arquivos-fonte (.cpp)
SRC_DIR  = src

# Busca automaticamente todos os arquivos .cpp dentro da pasta src/
ALL_SRCS = $(wildcard $(SRC_DIR)/*.cpp)

# Filtra a lista anterior removendo main.cpp e gerador.cpp,
# deixando apenas os arquivos auxiliares/bibliotecas compartilhadas
LIB_SRCS = $(filter-out $(SRC_DIR)/main.cpp $(SRC_DIR)/gerador.cpp, $(ALL_SRCS))

# Gera a lista de arquivos-objeto (.o) correspondentes aos arquivos em LIB_SRCS
LIB_OBJS = $(LIB_SRCS:.cpp=.o)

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
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regra para limpar os arquivos compilados (.o) e os executáveis gerados
clean:
	rm -f $(SRC_DIR)/*.o app gerador

# Declara que 'all' e 'clean' são nomes de comandos e não arquivos reais,
# evitando conflitos caso exista algum arquivo com esses nomes na pasta
.PHONY: all clean
