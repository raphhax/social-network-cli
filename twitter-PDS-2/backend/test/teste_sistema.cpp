//#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <iostream>
#include "doctest.h"
#include "sistema.hpp"
#include "usuarioComum.hpp"
#include "usuarioAdm.hpp"
#include "usuarioSeguranca.hpp"
#include <sstream>


class SistemaTestavel : public Sistema {
public:
    SistemaTestavel() : Sistema() {
        
        usuarios.clear();
        timeline = Timeline(0);
        idProxPost = 1;
    }

    
    std::shared_ptr<Usuario> verificar(const std::string &nome) {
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

    void adicionarUsuario(const std::shared_ptr<Usuario> &u) {
        usuarios.push_back(u);
    }

    void seguirUsuarioPublico() {
        seguirUsuario();
    }

    void addCurtidaPublico() {
        addCurtida();
    }

    void addComentarioPublico() {
        addComentario();
    }

    void deletarPostPublico() {
        deletarPost();
    }

    void alterarPerfilPublico() {
        alterarPerfil();
    }

   
    void carregarDados() override {}
    void salvarDados() override {}
};



TEST_CASE("Testar verificacao de usuario") {
    SistemaTestavel sistema;

    sistema.adicionarUsuario(std::make_shared<UsuarioComum>("pedro", "p@gmail.com"));
    sistema.adicionarUsuario(std::make_shared<UsuarioComum>("ana", "a@gmail.com"));

    CHECK(sistema.verificar("pedro") != nullptr);
    CHECK(sistema.verificar("ana") != nullptr);
    CHECK(sistema.verificar("fulano") == nullptr);
}



TEST_CASE("Testar criacao de post") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("Meu primeiro post de teste!\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.criarPostPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();

    CHECK(posts.size() == 1);
    CHECK(posts[0]->getConteudo() == "Meu primeiro post de teste!");
    CHECK(posts[0]->getAutorId() == pedro->getId());
    CHECK(posts[0]->getId() == 1);
}

TEST_CASE("Criar post vazio deve ser negado") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.criarPostPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    CHECK(posts.size() == 0);
}

TEST_CASE("Criar multiplos posts incrementa ID corretamente") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();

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

    std::cin.rdbuf(backup);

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

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("ana\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuarioPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getSeguindo().size() == 1);
    CHECK(pedro->getSeguindo()[0] == ana->getId());
    CHECK(ana->getSeguidores().size() == 1);
    CHECK(ana->getSeguidores()[0] == pedro->getId());
}

TEST_CASE("Seguir usuario inexistente nao altera listas") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    auto ana   = std::make_shared<UsuarioComum>("ana",   "a@gmail.com");

    sistema.adicionarUsuario(pedro);
    sistema.adicionarUsuario(ana);

    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("zezinho\n"); // nao existe
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuarioPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getSeguindo().empty());
    CHECK(ana->getSeguidores().empty());
}

TEST_CASE("Usuario nao pode seguir a si mesmo") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);

    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("pedro\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuarioPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getSeguindo().empty());
    CHECK(pedro->getSeguidores().empty());
}

TEST_CASE("Nao deve ser possivel seguir o mesmo usuario duas vezes") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    auto ana   = std::make_shared<UsuarioComum>("ana",   "a@gmail.com");

    sistema.adicionarUsuario(pedro);
    sistema.adicionarUsuario(ana);

    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream fakeInput("ana\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        sistema.seguirUsuarioPublico();
    }
    {
        std::istringstream fakeInput2("ana\n");
        std::cin.rdbuf(fakeInput2.rdbuf());
        sistema.seguirUsuarioPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getSeguindo().size() == 1);
    CHECK(pedro->getSeguindo()[0] == ana->getId());
}





TEST_CASE("Curtida em post inexistente nao altera nada") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream input("99\n"); // id nao existe
        std::cin.rdbuf(input.rdbuf());
        sistema.addCurtidaPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    CHECK(posts.empty());
}



TEST_CASE("Comentario vazio deve ser ignorado") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    
    {
        std::streambuf *backup = std::cin.rdbuf();
        std::istringstream input("Post\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.criarPostPublico();
        std::cin.rdbuf(backup);
    }

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream input("1\n\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.addComentarioPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    REQUIRE(posts.size() == 1);
    CHECK(posts[0]->getContagemComentarios() == 0);
}

TEST_CASE("Comentario em post inexistente nao adiciona nada") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream input("99\nComentario\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.addComentarioPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    CHECK(posts.empty());
}



TEST_CASE("Autor consegue deletar seu proprio post") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);

    
    sistema.setUsuarioAtivo(pedro->getId());
    {
        std::streambuf *backup = std::cin.rdbuf();
        std::istringstream input("Post do Pedro\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.criarPostPublico();
        std::cin.rdbuf(backup);
    }

    
    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream input("1\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.deletarPostPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    CHECK(posts.empty());
}



TEST_CASE("Usuario administrador pode deletar post de outro usuario") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    auto admin = std::make_shared<UsuarioAdm>("admin", "admin@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.adicionarUsuario(admin);

    
    sistema.setUsuarioAtivo(pedro->getId());
    {
        std::streambuf *backup = std::cin.rdbuf();
        std::istringstream input("Post do Pedro\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.criarPostPublico();
        std::cin.rdbuf(backup);
    }

   
    sistema.setUsuarioAtivo(admin->getId());
    std::streambuf *backup = std::cin.rdbuf();
    {
        std::istringstream input("1\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.deletarPostPublico();
    }
    std::cin.rdbuf(backup);

    auto posts = sistema.getPosts();
    CHECK(posts.empty());
}

TEST_CASE("Alterar nome do usuario") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        
        std::istringstream input("1\nNovoNome\n3\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.alterarPerfilPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getNome() == "NovoNome");
}

TEST_CASE("Alterar email do usuario") {
    SistemaTestavel sistema;

    auto pedro = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");
    sistema.adicionarUsuario(pedro);
    sistema.setUsuarioAtivo(pedro->getId());

    std::streambuf *backup = std::cin.rdbuf();
    {
        
        std::istringstream input("2\nnovoemail@gmail.com\n3\n");
        std::cin.rdbuf(input.rdbuf());
        sistema.alterarPerfilPublico();
    }
    std::cin.rdbuf(backup);

    CHECK(pedro->getEmail() == "novoemail@gmail.com");
}


