//#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "sistema.hpp"

TEST_CASE("Sistema - criação e métodos básicos") {
    Sistema s;

    CHECK_NOTHROW(s.registrarUsuario("Pedro", "pedro@ufmg.br", "123"));
    CHECK_NOTHROW(s.login("pedro@ufmg.br", "123"));
    CHECK_NOTHROW(s.logout());
    CHECK_NOTHROW(s.criarPost("Olá, mundo!"));
    CHECK_NOTHROW(s.deletarPost(1));
    CHECK_NOTHROW(s.curtirPost(1));
    CHECK_NOTHROW(s.comentarPost(1, "Comentário teste"));
    CHECK_NOTHROW(s.removerComentario(1, 1));
    CHECK_NOTHROW(s.carregarPosts());
    CHECK_NOTHROW(s.carregarDados());
    CHECK_NOTHROW(s.salvarDados());
    CHECK_NOTHROW(s.mostrarTimelineGlobal());
    CHECK_NOTHROW(s.mostrarTimelineSeguindo());
}