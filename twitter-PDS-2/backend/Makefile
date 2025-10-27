# Adiciona esta linha para evitar o erro 'Nothing to be done'
.PHONY: all test coverage clean

# Define o compilador
CXX = g++

# Define as flags de compilação
# -pthread foi removido, pois desativamos as threads no doctest
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude -D__USE_MINGW_ANSI_STDIO=1

# Flags de cobertura (para o gcovr)
COV_FLAGS = -fprofile-arcs -ftest-coverage

# Nome do executável de testes
TEST_RUNNER = testador

# Lista de arquivos fonte (.cpp) do seu programa
SRCS = src/usuario.cpp \
       src/post.cpp \
       src/comentario.cpp \
       src/curtida.cpp \
       src/autenticacao.cpp \
       src/gerenciadorDeDados.cpp \
       src/sistema.cpp \
       src/timeline.cpp \
       src/twitter.cpp

# Lista de arquivos fonte (.cpp) dos seus testes
TEST_SRCS = test/teste_main.cpp \
            test/teste_usuario.cpp \
            test/teste_post.cpp

# Converte listas de .cpp para .o (arquivos objeto), mantendo os caminhos
OBJS = $(SRCS:.cpp=.o)
TEST_OBJS = $(TEST_SRCS:.cpp=.o)

# Target principal: compila o testador
all: $(TEST_RUNNER)

# Regra para linkar o executável de testes
# A LINHA ABAIXO DEVE COMEÇAR COM UM TAB
$(TEST_RUNNER): $(OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TEST_RUNNER) $(OBJS) $(TEST_OBJS)

# Regra genérica para compilar qualquer arquivo .cpp para .o
# A LINHA ABAIXO DEVE COMEÇAR COM UM TAB
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Target para rodar os testes
# A LINHA ABAIXO DEVE COMEÇAR COM UM TAB
test: all
	./$(TEST_RUNNER)

# Target para gerar o relatório de cobertura
# AS 4 LINHAS ABAIXO DEVEM COMEÇAR COM UM TAB
coverage:
	$(MAKE) clean
	$(MAKE) all CXXFLAGS="$(CXXFLAGS) $(COV_FLAGS)"
	./$(TEST_RUNNER)
	gcovr -r . --print-summary --txt
	gcovr -r . --html --html-details -o coverage.html
	@echo "Relatório de cobertura gerado em coverage.html"

# Target para limpar os arquivos compilados e de cobertura
# A LINHA ABAIXO DEVE COMEÇAR COM UM TAB
clean:
	rm -f $(TEST_RUNNER) src/*.o test/*.o *.gcno *.gcda *.html