//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>
#include <string>

#include "doctest.h"
#include "post.hpp"
#include "comentario.hpp"

TEST_CASE("Testes da Classe Post") {

    //teste 1: verifica o construtor e getters 
    SUBCASE("Construtor e Getters (ID, Autor, Conteúdo)") {
        Post p(1, 10, "Meu primeiro post!");
        CHECK(p.getId() >= 0); //ID do post não negativo
        CHECK(p.getAutorId() >= 0); 
        CHECK_FALSE(p.getConteudo().empty()); //o conteúdo não pode ser vazio
    }

    //teste 2: verifica o getter de contagem de curtidas
    SUBCASE("Getter Contagem Curtidas (Inicial)") {
        Post p(2, 20, "Post teste curtidas");
        CHECK(p.contarCurtidas() >= 0); //número de curtidas não pode ser negativo
    }

    //teste 3: verifica o getter de contagem de comentários
    SUBCASE("Getter Contagem Comentarios (Inicial)") {
        Post p(3, 30, "Post teste comentarios");
        CHECK(p.getContagemComentarios() >= 0);//número de comentários não pode ser negativo
    }
}