#ifndef SISTEMA_HPP
#define SISTEMA_HPP

#include <vector>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "autenticacao.hpp"

class Sistema {
private:
    std::vector<Usuario> usuarios;
    std::vector<Post> posts;
    Autenticador autenticador;
    GerenciadorDados gerenciador;

public:
    Sistema();

    void registrarUsuario(const std::string& nome, const std::string& email, const std::string& senha);
    void login(const std::string& email, const std::string& senha);
    void logout();

    void criarPost(const std::string& conteudo);
    void deletarPost(int postId);
    void carregarPosts();
    void curtirPost(int postId);
    void comentarPost(int postId, const std::string& texto);
    void removerComentario(int postId, int comentarioId);

    void carregarDados();
    void salvarDados();

    void mostrarTimelineGlobal();
    void mostrarTimelineSeguindo();
};

#endif