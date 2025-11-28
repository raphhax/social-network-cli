#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "sistema.hpp"
#include <sstream>

class SistemaTestavel : public Sistema {
public:
    SistemaTestavel() : Sistema() {
        
        usuarios.clear();
        timeline = Timeline(0);
        idProxPost = 1;
    }

    
    std::shared_ptr<Usuario> verificar(const std::string& nome) {
        return verificarUsuario(nome);
    }

    void setUsuarioAtivo(int id) {
        idUsuarioAtivo = id;
        timeline = Timeline(id);
    }

    void criarPostPublico() {
        criarPost();
    }

    std::vector<std::shared_ptr<Post>> getPosts() {
        return timeline.getAllPosts();
    }

    void adicionarUsuario(const std::shared_ptr<Usuario>& u) {
        usuarios.push_back(u);
    }


    void seguirUsuarioPublico() {
        seguirUsuario();    
    }

    
    void carregarDados() override {}
    void salvarDados() override {}
};


TEST_CASE("Testar verificacao de usuario") {
    SistemaTestavel sistema;

    sistema.adicionarUsuario(std::make_shared<UsuarioComum>("pedro", "p@gmail.com"));
    sistema.adicionarUsuario(std::make_shared<UsuarioComum>("ana", "a@gmail.com"));

    CHECK( sistema.verificar("pedro") != nullptr );
    CHECK( sistema.verificar("ana") != nullptr );
    CHECK( sistema.verificar("fulano") == nullptr );
}

TEST_CASE("Testar criacao de post") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::istringstream fakeInput("Meu primeiro post de teste!\n");
    std::cin.rdbuf(fakeInput.rdbuf());

    sistema.criarPostPublico();

    auto posts = sistema.getPosts();

    CHECK(posts.size() == 1);
    CHECK(posts[0]->getConteudo() == "Meu primeiro post de teste!");
}

TEST_CASE("Criar post vazio deve ser negado") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::istringstream fakeInput("\n");  
    std::cin.rdbuf(fakeInput.rdbuf());

    sistema.criarPostPublico();

    auto posts = sistema.getPosts();

    CHECK(posts.size() == 0);  
}
TEST_CASE("Criar múltiplos posts incrementa ID corretamente") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    
    {
        std::istringstream input1("Primeiro\n");
        std::cin.rdbuf(input1.rdbuf());
        sistema.criarPostPublico();
    }


    {
        std::istringstream input2("Segundo\n");
        std::cin.rdbuf(input2.rdbuf());
        sistema.criarPostPublico();
    }

    auto posts = sistema.getPosts();

    CHECK(posts.size() == 2);
    CHECK(posts[0]->getId() == 1);
    CHECK(posts[1]->getId() == 2);
}

TEST_CASE("Seguir usuario valido adiciona seguindo corretamente") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    auto ana   = std::make_shared<UsuarioComum>("ana",   "a@gmail.com");

    sistema.adicionarUsuario(pedro);
    sistema.adicionarUsuario(ana);

    sistema.setUsuarioAtivo(pedro->getId());

    std::istringstream fakeInput("ana\n");
    std::cin.rdbuf(fakeInput.rdbuf());

    sistema.seguirUsuarioPublico();  

    CHECK(pedro->getSeguindo().size() == 1);
    CHECK(pedro->getSeguindo()[0] == ana->getId());
    CHECK(ana->getSeguidores().size() == 1);
    CHECK(ana->getSeguidores()[0] == pedro->getId());
}