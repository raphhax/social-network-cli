//#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "sistema.hpp"
#include "mock_gerenciadordados.hpp"

class SistemaTestavel : public Sistema {
public:
    SistemaTestavel(MockGerenciadorDados& mock): Sistema(reinterpret_cast<GerenciadorDados&>(mock)) {}
};


TEST_CASE("Sistema::verificarUsuario - retorna nullptr para usuario inexistente") {
    MockGerenciadorDados mock;
    SistemaTestavel sistema(mock);
    CHECK(sistema.verificarUsuario("pedro") == nullptr);
}
TEST_CASE("Sistema::verificarUsuario - retorna usuario existente") {
   
    MockGerenciadorDados mock;

    auto u = std::make_shared<UsuarioComum>("pedro", "p@gmail.com");

    mock.usuariosFake.push_back(u);
    SistemaTestavel sistema(mock);
   
    auto resultado = sistema.verificarUsuario("pedro");
    
    CHECK(resultado != nullptr);            
    CHECK(resultado->getNome() == "pedro"); 
}

TEST_CASE("Sistema::getNomePeloId - retorna nome correto para ID existente") {
    MockGerenciadorDados mock;

    auto u = std::make_shared<UsuarioComum>("joao", "j@gmail.com");
    mock.usuariosFake.push_back(u);

    SistemaTestavel sistema(mock);

    CHECK(sistema.getNomePeloId(u->getId()) == "joao");
}
TEST_CASE("Sistema::getNomePeloId - retorna 'Desconhecido' para ID inexistente") {
    MockGerenciadorDados mock;

    SistemaTestavel sistema(mock);

    CHECK(sistema.getNomePeloId(999) == "Desconhecido");
}

TEST_CASE("Sistema::registrarUsuario - cria usuarios corretamente") {
    MockGerenciadorDados mock;

    SUBCASE("Cria UsuarioComum (tipo 1)") {
        SistemaTestavel sistema(mock);
        sistema.registrarUsuario(1, "pedro", "p@gmail.com");

        auto& lista = mock.usuariosFake;

        CHECK(lista.size() == 1);                      
        CHECK(lista[0]->getNome() == "pedro");         
        CHECK(lista[0]->getEmail() == "p@gmail.com");  
        CHECK(lista[0]->nivelAcesso() == "Comum");     
        CHECK(sistema.getNomePeloId(lista[0]->getId()) == "pedro"); 
    }

    SUBCASE("Cria UsuarioAdm (tipo 2)") {
        MockGerenciadorDados mock2;
        SistemaTestavel sistema(mock2);
        sistema.registrarUsuario(2, "joao", "j@gmail.com");

        auto& lista = mock2.usuariosFake;

        CHECK(lista.size() == 1);
        CHECK(lista[0]->getNome() == "joao");
        CHECK(lista[0]->getEmail() == "j@gmail.com");
        CHECK(lista[0]->nivelAcesso() == "Admin");     
    }

    SUBCASE("Cria UsuarioSeguranca (tipo 3)") {
        MockGerenciadorDados mock3;
        SistemaTestavel sistema(mock3);
        sistema.registrarUsuario(3, "ana", "a@gmail.com");

        auto& lista = mock3.usuariosFake;

        CHECK(lista.size() == 1);
        CHECK(lista[0]->getNome() == "ana");
        CHECK(lista[0]->getEmail() == "a@gmail.com");
        CHECK(lista[0]->nivelAcesso() == "Seguranca"); 
    }
}
TEST_CASE("Sistema::seguirUsuario - diversos cenarios") {

    SUBCASE("Seguir usuario existente funciona") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        auto alvo = std::make_shared<UsuarioComum>("alvo", "alvo@gmail.com");

        mock.usuariosFake = { eu, alvo };

        SistemaTestavel sistema(mock);

        sistema.idUsuarioAtivo = eu->getId();

        std::istringstream fakeInput("alvo\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuario();

        CHECK(eu->getSeguindo().size() == 1);
        CHECK(eu->getSeguindo()[0] == alvo->getId());

        CHECK(alvo->getSeguidores().size() == 1);
        CHECK(alvo->getSeguidores()[0] == eu->getId());
    }

    SUBCASE("Nao pode seguir a si mesmo") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        mock.usuariosFake = { eu };

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = eu->getId();

        std::istringstream fakeInput("eu\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuario();

        CHECK(eu->getSeguindo().empty());
        CHECK(eu->getSeguidores().empty());
    }

    SUBCASE("Nao pode seguir usuario que nao existe") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        mock.usuariosFake = { eu };

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = eu->getId();

        std::istringstream fakeInput("fantasma\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuario();

        CHECK(eu->getSeguindo().empty());
    }

    SUBCASE("Nao pode seguir duas vezes a mesma pessoa") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        auto alvo = std::make_shared<UsuarioComum>("alvo", "alvo@gmail.com");

        mock.usuariosFake = { eu, alvo };

        eu->seguirUsuario(alvo->getId());         
        alvo->adicionarSeguidor(eu->getId());     

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = eu->getId();

        std::istringstream fakeInput("alvo\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuario();

        CHECK(eu->getSeguindo().size() == 1);
        CHECK(alvo->getSeguidores().size() == 1);
    }

    SUBCASE("Erro: usuario ativo nao existe") {
        MockGerenciadorDados mock;

        auto alvo = std::make_shared<UsuarioComum>("alvo", "alvo@gmail.com");
        mock.usuariosFake = { alvo };

        SistemaTestavel sistema(mock);

        sistema.idUsuarioAtivo = 999;  

        std::istringstream fakeInput("alvo\n");
        std::cin.rdbuf(fakeInput.rdbuf());

        sistema.seguirUsuario();

        CHECK(alvo->getSeguidores().empty());
    }
}

TEST_CASE("Sistema::deletarPost") {

    SUBCASE("Usuario comum deleta o próprio post (permitido)") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        mock.usuariosFake.push_back(eu);

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = eu->getId();

        auto p = std::make_shared<Post>(1, eu->getId(), "Meu post");
        sistema.timeline.addPost(p);

        std::istringstream fakeIn("1\n");
        std::cin.rdbuf(fakeIn.rdbuf());

        sistema.deletarPost();

        CHECK(sistema.timeline.getPost(1) == nullptr);
        CHECK(mock.postsSalvos.size() == 0); 
    }

    
    SUBCASE("Usuario comum tentando deletar post de outra pessoa (negado)") {
        MockGerenciadorDados mock;

        auto eu = std::make_shared<UsuarioComum>("eu", "eu@gmail.com");
        auto outro = std::make_shared<UsuarioComum>("outro", "o@gmail.com");
        mock.usuariosFake.push_back(eu);
        mock.usuariosFake.push_back(outro);

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = eu->getId();

        auto p = std::make_shared<Post>(1, outro->getId(), "Post do outro");
        sistema.timeline.addPost(p);

        std::istringstream fakeIn("1\n");
        std::cin.rdbuf(fakeIn.rdbuf());

        sistema.deletarPost();

        CHECK(sistema.timeline.getPost(1) != nullptr);
        CHECK(mock.postsSalvos.empty());
    }

    SUBCASE("Usuario administrador pode deletar posts de qualquer um") {
        MockGerenciadorDados mock;

        auto admin = std::make_shared<UsuarioAdm>("adm", "a@gmail.com");
        auto outro = std::make_shared<UsuarioComum>("user", "u@gmail.com");
        mock.usuariosFake.push_back(admin);
        mock.usuariosFake.push_back(outro);

        SistemaTestavel sistema(mock);
        sistema.idUsuarioAtivo = admin->getId();

        auto p = std::make_shared<Post>(1, outro->getId(), "Post comum");
        sistema.timeline.addPost(p);

        std::istringstream fakeIn("1\n");
        std::cin.rdbuf(fakeIn.rdbuf());

        sistema.deletarPost();

        CHECK(sistema.timeline.getPost(1) == nullptr);
        CHECK(mock.postsSalvos.size() == 0);
    }
}
