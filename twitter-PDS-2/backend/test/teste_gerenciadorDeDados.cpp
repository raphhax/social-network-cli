#include "doctest.h"
#include "gerenciadorDeDados.hpp"
#include "usuario.hpp"
#include "usuarioComum.hpp"
#include "post.hpp"
#include <vector>
#include <fstream>
#include <string>
#include <memory>

TEST_CASE("Testes da Classe GerenciadorDados") {
    const std::string caminhoUsuarios = "data/test_usuarios.csv";
    const std::string caminhoPosts = "data/test_posts.csv";
    GerenciadorDados g(caminhoUsuarios, caminhoPosts);
    
    SUBCASE("1. Criação do objeto e caminhos válidos") {
        CHECK_NOTHROW(GerenciadorDados(caminhoUsuarios, caminhoPosts));
    }

    SUBCASE("2. Salvamento de listas vazias") {
        std::vector<std::shared_ptr<Usuario>> usuarios;
        std::vector<std::shared_ptr<Post>> posts;
        
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.salvarPosts(posts));
    }

    SUBCASE("3. Salvamento e carregamento de usuários") {
        std::vector<std::shared_ptr<Usuario>> usuarios;
        
        
        auto user1 = std::make_shared<UsuarioComum>("Pedro", "pedro@ufmg.br");
        user1->setId(1); 
        user1->setSenha("senha123");
        usuarios.push_back(user1);

        auto user2 = std::make_shared<UsuarioComum>("Maria", "maria@ufmg.br");
        user2->setId(2);
        user2->setSenha("senha321");
        usuarios.push_back(user2);
        
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.carregarUsuarios());
        
        std::ifstream arquivoUsuarios(caminhoUsuarios);
        CHECK(arquivoUsuarios.good());
        arquivoUsuarios.close();
    }

    SUBCASE("4. Salvamento e carregamento de posts") {
        std::vector<std::shared_ptr<Post>> posts;
        
        // Post parece aceitar 3 argumentos, então mantemos assim:
        posts.push_back(std::make_shared<Post>(10, 1, "Primeiro post do Pedro"));
        posts.push_back(std::make_shared<Post>(11, 2, "Post da Maria"));
        
        CHECK_NOTHROW(g.salvarPosts(posts));
        CHECK_NOTHROW(g.carregarPosts());
        
        std::ifstream arquivoPosts(caminhoPosts);
        CHECK(arquivoPosts.good());
        arquivoPosts.close();
    }

    SUBCASE("5. Chamada sequencial dos métodos principais") {
        std::vector<std::shared_ptr<Usuario>> usuarios;
        std::vector<std::shared_ptr<Post>> posts;
        
        CHECK_NOTHROW(g.salvarUsuarios(usuarios));
        CHECK_NOTHROW(g.carregarUsuarios());
        CHECK_NOTHROW(g.salvarPosts(posts));
        CHECK_NOTHROW(g.carregarPosts());
    }
}