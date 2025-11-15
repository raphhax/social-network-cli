CC = g++
CFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude -D__USE_MINGW_ANSI_STDIO=1

TEST_EXEC = build/testador
MAIN_EXEC = build/main

build:
	mkdir -p build

# programa
build/usuario.o: build src/usuario.cpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/usuario.cpp -o $@

build/post.o: build src/post.cpp include/post.hpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/post.cpp -o $@

build/comentario.o: build src/comentario.cpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/comentario.cpp -o $@

build/autenticacao.o: build src/autenticacao.cpp include/autenticacao.hpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/autenticacao.cpp -o $@

build/gerenciadorDeDados.o: build src/gerenciadorDeDados.cpp include/gerenciadorDeDados.hpp
	$(CC) $(CFLAGS) -c src/gerenciadorDeDados.cpp -o $@

build/sistema.o: build src/sistema.cpp include/sistema.hpp
	$(CC) $(CFLAGS) -c src/sistema.cpp -o $@

build/timeline.o: build src/timeline.cpp include/timeline.hpp
	$(CC) $(CFLAGS) -c src/timeline.cpp -o $@

build/main.o: build src/main.cpp
	$(CC) $(CFLAGS) -c src/main.cpp -o $@

# Testes
build/teste_main.o: build test/teste_main.cpp
	$(CC) $(CFLAGS) -c test/teste_main.cpp -o $@

build/teste_usuario.o: build test/teste_usuario.cpp include/usuario.hpp
	$(CC) $(CFLAGS) -c test/teste_usuario.cpp -o $@

build/teste_post.o: build test/teste_post.cpp include/post.hpp
	$(CC) $(CFLAGS) -c test/teste_post.cpp -o $@

build/teste_comentario.o: build test/teste_comentario.cpp include/comentario.hpp
	$(CC) $(CFLAGS) -c test/teste_comentario.cpp -o $@

build/teste_timeline.o: build test/teste_timeline.cpp include/timeline.hpp include/post.hpp
	$(CC) $(CFLAGS) -c test/teste_timeline.cpp -o $@

# Link
$(TEST_EXEC): build/usuario.o build/post.o build/comentario.o \
              build/autenticacao.o build/gerenciadorDeDados.o build/sistema.o \
              build/timeline.o \
              build/teste_main.o build/teste_usuario.o build/teste_timeline.o build/teste_post.o build/teste_comentario.o
	$(CC) $(CFLAGS) -o $@ $^

$(MAIN_EXEC): build/usuario.o build/post.o build/comentario.o \
              build/autenticacao.o build/gerenciadorDeDados.o build/sistema.o \
              build/timeline.o build/main.o
	$(CC) $(CFLAGS) -o $@ $^

all: $(TEST_EXEC)

test: all
	./$(TEST_EXEC)

run: $(MAIN_EXEC)
	./$(MAIN_EXEC)

clean:
	rm -rf build