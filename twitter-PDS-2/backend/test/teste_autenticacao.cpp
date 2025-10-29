#include "doctest.h"
#include "autenticacao.hpp"
#include "usuario.hpp"
#include <vector>

TEST_CASE("Testes da Classe Autenticador") {
    Autenticador a;
    std::vector<Usuario> usuarios;

    // Configuração de um usuário para os testes (SETUP)
    // O teste depende que este usuário esteja na lista
    Usuario user_valido(100, "Teste User", "teste@ufmg.br", "senha");
    usuarios.push_back(user_valido);

    SUBCASE("1. Status Inicial e Logout Básico") {
        // Verifica que o status inicial é deslogado
        CHECK_FALSE(a.verificarLogin());
        
        // Verifica que chamar logout() em estado deslogado não causa exceção
        CHECK_NOTHROW(a.logout());
        CHECK(a.getUsuarioLogado() == nullptr);
    }

    SUBCASE("2. Login Bem-Sucedido e Verificação de Status") {
        a.logout(); // Assegura que o estado está limpo
        
        // Tenta login com credenciais válidas
        CHECK_NOTHROW(a.realizarLogin("teste@ufmg.br", "senha", usuarios));
        
        // Verifica se o login foi bem-sucedido
        CHECK(a.verificarLogin());
        CHECK(a.getUsuarioLogado() != nullptr);
        
        // Verifica se o usuário logado é o correto (usando getId() corrigido)
        CHECK(a.getUsuarioLogado()->getId() == 100); 
        
        a.logout(); // Limpa o estado para o próximo subcase
    }

    SUBCASE("3. Login Mal-Sucedido (Credenciais Inválidas)") {
        a.logout(); // Assegura que o estado está limpo
        
        // Tenta login com senha errada
        a.realizarLogin("teste@ufmg.br", "senha_errada", usuarios);
        CHECK_FALSE(a.verificarLogin());
        CHECK(a.getUsuarioLogado() == nullptr);

        // Tenta login com email que não existe na lista
        a.realizarLogin("usuario_nao_encontrado@ufmg.br", "senha", usuarios);
        CHECK_FALSE(a.verificarLogin());
        CHECK(a.getUsuarioLogado() == nullptr);
    }
}