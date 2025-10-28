//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>
#include <string>

#include "doctest.h"
#include "usuario.hpp"

TEST_CASE("Testes da Classe Usuario") {
    //teste 1: verifica o construtor e getters de ID e nome
    SUBCASE("Construtor e Getters (ID, Nome)") {
        Usuario u(1, "Joao Silva", "joao@email.com", "senha123");
        CHECK(u.getId() >= 0); //ID deve ser não-negativo
        CHECK_FALSE(u.getNome().empty()); // nome não deve ser vazio
    }

    //teste 2: verifica o getter de contagem de 'seguindo'
    SUBCASE("Getter Numero Seguindo (Inicial)") {
        Usuario u(2, "Maria", "maria@email.com", "123");
        CHECK(u.get_num_seguindo() >= 0); //número de seguindo deve ser positivo
    }

    //teste 3: verifica o getter de Nickname
    SUBCASE("Getter Nickname (Validade Mínima)") {
        Usuario u(3, "Carlos", "carlos@email.com", "abc");
        CHECK(u.getNickname().length() >= 2); //nome deve ter ao menos 2 letras.
    }
}