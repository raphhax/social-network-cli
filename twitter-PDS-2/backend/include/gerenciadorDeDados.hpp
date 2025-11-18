#ifndef GERENCIADOR_DADOS_HPP
#define GERENCIADOR_DADOS_HPP

#include <string>
#include <memory>
#include <vector>
#include <utility>
#include "usuario.hpp"
#include "post.hpp"
#include "comentario.hpp"
#include "nlohmann/json.hpp"

using namespace std;

void from_json(const nlohmann::json& j, std::shared_ptr<Usuario>& u);

class GerenciadorDados {
private:
    string caminhoUsuarios;
    string caminhoPosts;
    string caminhoComentarios; 

public:
    
    GerenciadorDados(const string& caminhoUsuarios, const string& caminhoPosts);
    GerenciadorDados(const string& caminhoUsuarios, const string& caminhoPosts,
                     const string& caminhoComentarios);

    void salvarUsuarios(const std::vector<std::shared_ptr<Usuario>>& usuarios);
    std::vector<std::shared_ptr<Usuario>> carregarUsuarios();

    void salvarPosts(const std::vector<std::shared_ptr<Post>>& posts);
    std::vector<std::shared_ptr<Post>> carregarPosts();

    void salvarComentarios(const std::vector<std::pair<int, Comentario>>& lista);
    std::vector<std::pair<int, Comentario>> carregarComentarios();

    std::vector<std::shared_ptr<Post>> buscarPostsPorPalavrasChave(const std::vector<std::string>& palavrasChave);
};

#endif 
