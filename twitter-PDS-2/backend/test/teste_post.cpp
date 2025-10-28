//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>
#include <string>

#include "doctest.h"
#include "post.hpp"
#include "comentario.hpp"

TEST_CASE("Testes da Classe Post") {

    SUBCASE("Getters Básicos (ID, Autor, Conteúdo)") {
        Post p(1, 10, "Conteúdo do Post");
        CHECK(p.getId() == 1);
        CHECK(p.getAutorId() == 10);
        CHECK(p.getConteudo() == "Conteúdo do Post");
    }

    SUBCASE("Contagens Iniciais (Curtidas, Comentários)") {
        Post p(2, 20, "Outro Post");
        CHECK(p.contarCurtidas() == 0);         
        CHECK(p.getContagemComentarios() == 0); 
    }
}