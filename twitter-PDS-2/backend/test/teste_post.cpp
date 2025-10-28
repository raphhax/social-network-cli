//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>

#include "doctest.h"
#include "post.hpp"
#include "comentario.hpp"


TEST_CASE("Testes da Classe Post") {

    // teste 1: construtor e getters básicos
    SUBCASE("Construtor e Getters") {
        Post p(1, 10, "Meu primeiro post!");
        CHECK(p.getId() == 1);
        CHECK(p.getAutorId() == 10);
        CHECK(p.getConteudo() == "Meu primeiro post!");
    }

    // teste 2: adicionar e contar curtidas
    SUBCASE("Adicionar Curtidas") {
        Post p(2, 20, "Post para curtir");
        CHECK(p.contarCurtidas() == 0);

        p.adicionarCurtida(101);
        CHECK(p.contarCurtidas() == 1);

        p.adicionarCurtida(102);
        CHECK(p.contarCurtidas() == 2);

        // tentar adicionar a mesma curtida novamente 
        p.adicionarCurtida(101);
        CHECK(p.contarCurtidas() == 2);
    }

    // teste 3: remover Curtidas
    SUBCASE("Remover Curtidas") {
        Post p(3, 30, "Post com curtidas");
        p.adicionarCurtida(201);
        p.adicionarCurtida(202);
        CHECK(p.contarCurtidas() == 2);

        p.removerCurtida(201);
        CHECK(p.contarCurtidas() == 1);

        // tentar remover curtida inexistente 
        CHECK(p.contarCurtidas() == 1);

        p.removerCurtida(202);
        CHECK(p.contarCurtidas() == 0);
    }

    // teste 4: adicionar Comentários
    SUBCASE("Adicionar Comentarios") {
        Post p(4, 40, "Post para comentar");
        Comentario c1(10, 301, "Primeiro comentario!");
        Comentario c2(11, 302, "Segundo comentario!");

        CHECK(p.getContagemComentarios() == 0);

        p.adicionarComentario(c1);
        CHECK(p.getContagemComentarios() == 1);

        p.adicionarComentario(c2);
        CHECK(p.getContagemComentarios() == 2);
    }

    // teste 5: remover Comentários
    SUBCASE("Remover Comentarios") {
        Post p(5, 50, "Post com comentarios");
        Comentario c1(20, 401, "Comentario A");
        Comentario c2(21, 402, "Comentario B");
        p.adicionarComentario(c1);
        p.adicionarComentario(c2);
        CHECK(p.getContagemComentarios() == 2);

        p.removerComentario(20); 
        CHECK(p.getContagemComentarios() == 1);

        // tentar remover comentário inexistente
        p.removerComentario(25);
        CHECK(p.getContagemComentarios() == 1);

        p.removerComentario(21);
        CHECK(p.getContagemComentarios() == 0);
    }

    // Teste 6: interação Completa 
    SUBCASE("Curtidas e Comentarios Juntos") {
        Post p(6, 60, "Post interativo");
        Comentario c(30, 501, "Que legal!");

        CHECK(p.contarCurtidas() == 0);
        CHECK(p.getContagemComentarios() == 0);

        p.adicionarCurtida(601);
        p.adicionarComentario(c);

        CHECK(p.contarCurtidas() == 1);
        CHECK(p.getContagemComentarios() == 1);

        p.removerCurtida(601);
        CHECK(p.contarCurtidas() == 0);

        p.removerComentario(30);
        CHECK(p.getContagemComentarios() == 0);
    }
}