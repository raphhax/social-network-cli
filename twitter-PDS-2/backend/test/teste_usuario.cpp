//#include <io.h>
#include <stdio.h>
#include <time.h>
#include <mutex>

#include "doctest.h"
#include "usuario.hpp"

TEST_CASE("Testes da Classe Usuario") {

    // teste 1: construtor e getters básicos
    SUBCASE("Construtor e Getters") {
        Usuario u(1, "Joao Silva", "joao@email.com", "senha123");
        CHECK(u.getId() == 1); // Adicionado teste para ID
        CHECK(u.getNome() == "Joao Silva");
    }

    // teste 2: seguir e deixar de seguir usuários
    SUBCASE("Seguir e Deixar de Seguir Usuarios") {
        Usuario u1(1, "Ana Souza", "ana@email.com", "senha123");
        Usuario u2(2, "Carlos Lima", "carlos@email.com", "abc");

        CHECK(u1.get_num_seguindo() == 0);

        u1.seguirUsuario(2);
        
        CHECK(u1.get_num_seguindo() == 1);

        u1.deixarDeSeguir(2);

        CHECK(u1.get_num_seguindo() == 0);
    }

    // teste 3: edição de perfil
    SUBCASE("Editar Perfil") {
        Usuario u(3, "Maria Oliveira", "maria@email.com", "senha");
        u.editarPerfil("Maria Santos"); 
        CHECK(u.getNome() == "Maria Santos");
    }

    // teste 4: adicionar e remover seguidores 
    SUBCASE("Adicionar e Remover Seguidores") {
        Usuario u(4, "Pedro Costa", "pedro@email.com", "123");

        u.adicionarSeguidor(10);
        u.adicionarSeguidor(11);

        u.removerSeguidor(10);

        u.removerSeguidor(11);
    }

    // teste 5: criar post
    SUBCASE("Criar Post") {
        Usuario u(5, "Sofia Alves", "sofia@email.com", "xyz");
        CHECK_NOTHROW(u.criarPost("Meu novo post!"));
    }

    // teste 6: remover post 
    SUBCASE("Remover Post") {
        Usuario u(6, "Lucas Martins", "lucas@email.com", "senha");
        int idPostParaRemover = 123; // ID Fictício
        CHECK_NOTHROW(u.removerPost(idPostParaRemover));
    }
}