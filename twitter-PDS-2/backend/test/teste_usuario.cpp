//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>
#include <string>

#include "doctest.h"
#include "usuario.hpp"

TEST_CASE("Testes da Classe Usuario") {

    /*
    SUBCASE("Editar Perfil - Verifica Mudança no Nome") {
        Usuario u(1, "Joao Silva", "joao@email.com", "senha123");
        std::string novoNome = "Joao Silva";
        u.editarPerfil(novoNome);
        CHECK(u.getNome() == novoNome); 
    }

    SUBCASE("Criar e Remover Post - Verifica Chamada") {
        Usuario u(2, "Maria", "maria@email.com", "123");
        CHECK_NOTHROW(u.criarPost("Conteúdo do post"));
        CHECK_NOTHROW(u.removerPost(1));
    }

    SUBCASE("Seguir e Adicionar Seguidor - Verifica Mudança nas Contagens") {
        Usuario u(3, "Carlos", "carlos@email.com", "abc");
        int outroUsuarioId = 10;
        int idSeguidor = 20;

        u.seguirUsuario(outroUsuarioId);
        CHECK(u.get_num_seguindo() >= 0);
    }
        */
}