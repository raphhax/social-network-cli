CC = g++
CFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude -D__USE_MINGW_ANSI_STDIO=1
TEST_EXEC = build/testador

#Excluir curtidas
#nao existe mais twitter.hpp, o twitter passará a se chamar main


build/usuario.o: src/usuario.cpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/usuario.cpp -o build/usuario.o

build/post.o: src/post.cpp include/post.hpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/post.cpp -o build/post.o

build/comentario.o: src/comentario.cpp include/comentario.hpp
	$(CC) $(CFLAGS) -c src/comentario.cpp -o build/comentario.o

build/curtida.o: src/curtida.cpp include/curtida.hpp
	$(CC) $(CFLAGS) -c src/curtida.cpp -o build/curtida.o

build/autenticacao.o: src/autenticacao.cpp include/autenticacao.hpp include/usuario.hpp
	$(CC) $(CFLAGS) -c src/autenticacao.cpp -o build/autenticacao.o

build/gerenciadorDeDados.o: src/gerenciadorDeDados.cpp include/gerenciadorDeDados.hpp
	$(CC) $(CFLAGS) -c src/gerenciadorDeDados.cpp -o build/gerenciadorDeDados.o

build/sistema.o: src/sistema.cpp include/sistema.hpp
	$(CC) $(CFLAGS) -c src/sistema.cpp -o build/sistema.o

build/timeline.o: src/timeline.cpp include/timeline.hpp
	$(CC) $(CFLAGS) -c src/timeline.cpp -o build/timeline.o

build/main.o: src/main.cpp include/main.hpp
	$(CC) $(CFLAGS) -c src/main.cpp -o build/main.o


# testes
# OBSERVACAO DOS NOSSSOS TESTES:
# Os demais testes, alem desses abaixo, estao aptos a funcionar quando criarmos usuarios nos proximos posts,
# portanto, por enquanto, sao obsoletos. Apenas os testes abaixo funcionam, sendo expandidos em 19 testes ao todo
build/teste_main.o: test/teste_main.cpp
	$(CC) $(CFLAGS) -c test/teste_main.cpp -o build/teste_main.o

build/teste_usuario.o: test/teste_usuario.cpp include/usuario.hpp
	$(CC) $(CFLAGS) -c test/teste_usuario.cpp -o build/teste_usuario.o

build/teste_post.o: test/teste_post.cpp include/post.hpp
	$(CC) $(CFLAGS) -c test/teste_post.cpp -o build/teste_post.o

build/teste_comentario.o: test/teste_comentario.cpp include/comentario.hpp
	$(CC) $(CFLAGS) -c test/teste_comentario.cpp -o build/teste_comentario.o

build/teste_timeline.o: test/teste_timeline.cpp include/timeline.hpp include/post.hpp
	$(CC) $(CFLAGS) -c test/teste_timeline.cpp -o build/teste_timeline.o


$(TEST_EXEC): build/usuario.o build/post.o build/comentario.o build/curtida.o \
              build/autenticacao.o build/gerenciadorDeDados.o build/sistema.o \
              build/timeline.o build/main.o \
              build/teste_main.o build/teste_usuario.o build/teste_timeline.o build/teste_post.o build/teste_comentario.o
	$(CC) $(CFLAGS) -o $(TEST_EXEC) $^

MAIN_EXEC = build/main

$(MAIN_EXEC): build/usuario.o build/post.o build/comentario.o build/curtida.o \
              build/autenticacao.o build/gerenciadorDeDados.o build/sistema.o \
              build/timeline.o build/main.o
	$(CC) $(CFLAGS) -o $(MAIN_EXEC) $^


all: $(TEST_EXEC)

test: all
	./$(TEST_EXEC)

run: $(MAIN_EXEC)
	./$(MAIN_EXEC)

clean:
	rm -f build/*.o $(TEST_EXEC) $(MAIN_EXEC)