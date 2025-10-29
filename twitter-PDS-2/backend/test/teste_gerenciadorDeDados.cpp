#include "doctest.h"
#include "gerenciadorDeDados.hpp"
#include "usuario.hpp"
#include "post.hpp"
#include <vector>
#include <fstream>
#include <string>

TEST_CASE("Testes da Classe GerenciadorDados") {
    const std::string caminhoUsuarios = "data/test_usuarios.csv";
    const std::string caminhoPosts = "data/test_posts.csv";
    GerenciadorDados g(caminhoUsuarios, caminhoPosts);
    
    SUBCASE("1. Criação do objeto e caminhos válidos") {
        CHECK_NOTHROW(GerenciadorDados(caminhoUsuarios, caminhoPosts));
    }

    SUBCASE("2. Salvamento de listas vazias") {
        std::vector<Usuario> usuarios;
        std::vector<Post> posts;
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.salvarPosts(posts));
    }

    SUBCASE("3. Salvamento e carregamento de usuários") {
        std::vector<Usuario> usuarios;
        usuarios.emplace_back(1, "Pedro", "pedro@ufmg.br", "senha123");
        usuarios.emplace_back(2, "Maria", "maria@ufmg.br", "senha321");
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.carregarUsuarios());
        std::ifstream arquivoUsuarios(caminhoUsuarios);
        CHECK(arquivoUsuarios.good());
        arquivoUsuarios.close();
    }

    SUBCASE("4. Salvamento e carregamento de posts") {
        std::vector<Post> posts;
        posts.emplace_back(10, 1, "Primeiro post do Pedro");
        posts.emplace_back(11, 2, "Post da Maria");
        CHECK_NOTHROW(g.salvarPosts(posts));
        CHECK_NOTHROW(g.carregarPosts());
        std::ifstream arquivoPosts(caminhoPosts);
        CHECK(arquivoPosts.good());
        arquivoPosts.close();
    }

    SUBCASE("5. Chamada sequencial dos métodos principais") {
        std::vector<Usuario> usuarios;
        std::vector<Post> posts;
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.carregarUsuarios());
        CHECK_NOTHROW(g.salvarPosts(posts));
        CHECK_NOTHROW(g.carregarPosts());
    }
}
