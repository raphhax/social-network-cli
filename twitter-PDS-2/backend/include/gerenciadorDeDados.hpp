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

    void salvarUsuarios(const vector<Usuario>& usuarios);
    vector<Usuario> carregarUsuarios();

    void salvarPosts(const vector<Post>& posts);
    vector<Post> carregarPosts();

    void salvarComentarios(const vector<pair<int, Comentario>>& lista);
    vector<pair<int, Comentario>> carregarComentarios();
};

#endif 
