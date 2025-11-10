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

    //void registrarUsuario(const std::string& nome, const std::string& email, const std::string& senha); // nao usada ainda
    //void login(const std::string& email, const std::string& senha); // nao usada ainda
    //void logout(); // nao usada ainda

    void criarPost(const std::string& conteudo);
    //void deletarPost(int postId); // nao usada ainda
    //void carregarPosts();// nao usada ainda
    void curtirPost(int postId);
    void comentarPost(int postId, const std::string& texto); 
    // void removerComentario(int postId, int comentarioId); // nao usada ainda

    void carregarDados();
    void salvarDados();

    void mostrarTimelineGlobal();
    // void mostrarTimelineSeguindo(); // nao usada ainda
};

#endif