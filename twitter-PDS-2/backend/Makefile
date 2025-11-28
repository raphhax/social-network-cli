CC = g++
CFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude -D__USE_MINGW_ANSI_STDIO=1

BUILD_DIR = build
DATA_DIR = data

$(BUILD_DIR):
	mkdir -p build
	mkdir -p data

OBJ = \
	build/usuario.o \
	build/usuarioComum.o \
	build/usuarioAdm.o \
	build/usuarioSeguranca.o \
	build/post.o \
	build/comentario.o \
	build/autenticacao.o \
	build/gerenciadorDeDados.o \
	build/sistema.o \
	build/timeline.o

# REMOVI O TESTE DE AUTENTICACAO DAQUI
TEST_OBJ = \
	build/teste_usuario.o \
	build/teste_post.o \
	build/teste_comentario.o \
	build/teste_timeline.o \
	build/teste_sistema.o \
	build/teste_gerenciadorDeDados.o \
	build/teste_main.o

$(OBJ) $(TEST_OBJ): | $(BUILD_DIR)

all: build/main


# --- PROGRAMA NORMAL ---

build/usuario.o: src/usuario.cpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/usuario.cpp -o build/usuario.o

build/usuarioComum.o: src/usuarioComum.cpp include/usuarioComum.hpp
	$(CC) $(CFLAGS) -c src/usuarioComum.cpp -o build/usuarioComum.o

build/usuarioAdm.o: src/usuarioAdm.cpp include/usuarioAdm.hpp
	$(CC) $(CFLAGS) -c src/usuarioAdm.cpp -o build/usuarioAdm.o

build/usuarioSeguranca.o: src/usuarioSeguranca.cpp include/usuarioSeguranca.hpp
	$(CC) $(CFLAGS) -c src/usuarioSeguranca.cpp -o build/usuarioSeguranca.o

build/post.o: src/post.cpp include/post.hpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/post.cpp -o build/post.o

build/comentario.o: src/comentario.cpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/comentario.cpp -o build/comentario.o

build/autenticacao.o: src/autenticacao.cpp include/autenticacao.hpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/autenticacao.cpp -o build/autenticacao.o

build/gerenciadorDeDados.o: src/gerenciadorDeDados.cpp include/gerenciadorDeDados.hpp
	$(CC) $(CFLAGS) -c src/gerenciadorDeDados.cpp -o build/gerenciadorDeDados.o

build/sistema.o: src/sistema.cpp include/sistema.hpp include/timeline.hpp
	$(CC) $(CFLAGS) -c src/sistema.cpp -o build/sistema.o

build/timeline.o: src/timeline.cpp include/timeline.hpp include/post.hpp
	$(CC) $(CFLAGS) -c src/timeline.cpp -o build/timeline.o

build/main.o: src/main.cpp
	$(CC) $(CFLAGS) -c src/main.cpp -o build/main.o


# --- TESTES ---

build/teste_usuario.o: test/teste_usuario.cpp
	$(CC) $(CFLAGS) -c test/teste_usuario.cpp -o build/teste_usuario.o

build/teste_post.o: test/teste_post.cpp
	$(CC) $(CFLAGS) -c test/teste_post.cpp -o build/teste_post.o

build/teste_comentario.o: test/teste_comentario.cpp
	$(CC) $(CFLAGS) -c test/teste_comentario.cpp -o build/teste_comentario.o

build/teste_timeline.o: test/teste_timeline.cpp
	$(CC) $(CFLAGS) -c test/teste_timeline.cpp -o build/teste_timeline.o

build/teste_sistema.o: test/teste_sistema.cpp
	$(CC) $(CFLAGS) -c test/teste_sistema.cpp -o build/teste_sistema.o

build/teste_gerenciadorDeDados.o: test/teste_gerenciadorDeDados.cpp
	$(CC) $(CFLAGS) -c test/teste_gerenciadorDeDados.cpp -o build/teste_gerenciadorDeDados.o

build/teste_main.o: test/teste_main.cpp
	$(CC) $(CFLAGS) -c test/teste_main.cpp -o build/teste_main.o


# --- LINKAGEM ---

build/main: $(OBJ) build/main.o
	$(CC) $(CFLAGS) -o build/main $(OBJ) build/main.o

test: $(OBJ) $(TEST_OBJ)
	$(CC) $(CFLAGS) -o build/testador $(OBJ) $(TEST_OBJ)
	./build/testador

run: build/main
	./build/main

clean:
	-rm -rf build
	-rm -rf data