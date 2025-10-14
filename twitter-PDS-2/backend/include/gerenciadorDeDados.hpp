#ifndef GERENCIADOR_DADOS_HPP
#define GERENCIADOR_DADOS_HPP

#include <vector>
#include "usuario.hpp"
#include "post.hpp"

class GerenciadorDados {
private:
    std::string caminhoUsuarios;
    std::string caminhoPosts;

public:
    GerenciadorDados(const std::string& caminhoUsuarios, const std::string& caminhoPosts);

    void salvarUsuarios(const std::vector<Usuario>& usuarios);
    std::vector<Usuario> carregarUsuarios();

    void salvarPosts(const std::vector<Post>& posts);
    std::vector<Post> carregarPosts();
};

#endif