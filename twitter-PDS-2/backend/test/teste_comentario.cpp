#include "doctest.h"
#include "comentario.hpp"

TEST_CASE("Teste da Classe Comentario"){
    
    SUBCASE("Getters Basicos (ID, Autor, Conteudo)"){
        Comentario c(1, 15, "Isso eh um comentario");
        CHECK(c.getId() == 1);
        CHECK(c.getAutorId() == 15);
        CHECK(c.getTexto() == "Isso eh um comentario");
    }

    SUBCASE("Mensagem Vazia"){
        CHECK_THROWS_AS(Comentario(2, 12, ""), std::invalid_argument);
    }

    SUBCASE("Censura de Palavrao"){
        Comentario c(4, 20, "Que comentario do caralho");
        CHECK(c.getTexto() == "Que comentario do *******");
    }

    SUBCASE("Censura Multiplos Palavroes"){
        Comentario c(4, 20, "Porra, que comentario do caralho");
        CHECK(c.getTexto() == "*****, que comentario do *******");
    }
}