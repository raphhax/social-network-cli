#include "doctest.h"
#include "autenticacao.hpp"
#include "usuario.hpp"
#include <vector>

TEST_CASE("Testes da Classe Autenticador") {
    Autenticador a;
    std::vector<Usuario> usuarios;

    Usuario user_valido(100, "Teste User", "teste@ufmg.br", "senha");
    usuarios.push_back(user_valido);

    SUBCASE("1. Status Inicial e Logout Básico") {
        CHECK_FALSE(a.verificarLogin());
        CHECK_NOTHROW(a.logout());
        CHECK(a.getUsuarioLogado() == nullptr);
    }

    SUBCASE("2. Login Bem-Sucedido e Verificação de Status") {
        a.logout(); 
        CHECK_NOTHROW(a.realizarLogin("teste@ufmg.br", "senha", usuarios));
        CHECK(a.verificarLogin());
        CHECK(a.getUsuarioLogado() != nullptr);
        CHECK(a.getUsuarioLogado()->getId() == 100); 
        
        a.logout(); 
    }

    SUBCASE("3. Login Mal-Sucedido (Credenciais Inválidas)") {
        a.logout(); 
        a.realizarLogin("teste@ufmg.br", "senha_errada", usuarios);
        CHECK_FALSE(a.verificarLogin());
        CHECK(a.getUsuarioLogado() == nullptr);
        a.realizarLogin("usuario_nao_encontrado@ufmg.br", "senha", usuarios);
        CHECK_FALSE(a.verificarLogin());
        CHECK(a.getUsuarioLogado() == nullptr);
    }
}