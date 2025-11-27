#pragma once
#include <vector>
#include <memory>
#include "usuario.hpp"
#include "post.hpp"

class MockGerenciadorDados {
public:
    std::vector<std::shared_ptr<Usuario>> usuariosFake;
    std::vector<std::shared_ptr<Post>> postsFake;

    MockGerenciadorDados() {}

    std::vector<std::shared_ptr<Usuario>> carregarUsuarios() {
        return usuariosFake;
    }

    std::vector<std::shared_ptr<Post>> carregarPosts() {
        return postsFake;
    }

    void salvarUsuarios(const std::vector<std::shared_ptr<Usuario>>& u) {
        usuariosFake = u;
    }

    void salvarPosts(const std::vector<std::shared_ptr<Post>>& p) {
        postsFake = p;
    }
};