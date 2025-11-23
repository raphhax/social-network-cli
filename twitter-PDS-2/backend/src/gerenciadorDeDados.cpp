#include "gerenciadorDeDados.hpp"
#include "usuarioComum.hpp" 
#include "usuarioAdm.hpp"  
#include "usuarioSeguranca.hpp"
#include "post.hpp"         
#include "comentario.hpp" 
#include <fstream>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

void from_json(const json& j, std::shared_ptr<Usuario>& u) {
    std::string type = j.at("type").get<std::string>();
    
    if (type == "Comum") {
        u = std::make_shared<UsuarioComum>("", ""); 
    } else if (type == "Admin") {
        u = std::make_shared<UsuarioAdm>("", "");
    
    } else if (type == "Seguranca") {
        u = std::make_shared<UsuarioSeguranca>("", "");

    } else {
        throw std::runtime_error("Tipo de usuario desconhecido no JSON: " + type);
    }
    u->from_json(j);
}

GerenciadorDados::GerenciadorDados(const std::string& usuarios, const std::string& posts)
    : caminhoUsuarios(usuarios), caminhoPosts(posts) {}

GerenciadorDados::GerenciadorDados(const std::string& usuarios, const std::string& posts, const std::string& comentarios)
    : caminhoUsuarios(usuarios), caminhoPosts(posts), caminhoComentarios(comentarios) {}

void GerenciadorDados::salvarUsuarios(const std::vector<std::shared_ptr<Usuario>>& usuarios) {
    json j_array = json::array();

    for (const auto& u_ptr : usuarios) {
        json j_user;
        u_ptr->to_json(j_user);
        j_array.push_back(j_user);
    }

    std::ofstream out(caminhoUsuarios);
    if (!out) {
        throw std::runtime_error("Nao foi possivel abrir arquivo de usuarios para escrita");
    }
    out << j_array.dump(4);
}

std::vector<std::shared_ptr<Usuario>> GerenciadorDados::carregarUsuarios() {
    std::ifstream in(caminhoUsuarios);
    if (!in) {
        return {}; 
    }

    json j_array;
    try {
        in >> j_array; 
        if (!j_array.is_array() || j_array.empty()) {
            return {};
        }

        return j_array.get<std::vector<std::shared_ptr<Usuario>>>();

    } catch (...) {
        return {};
    }
}

void GerenciadorDados::salvarPosts(const std::vector<std::shared_ptr<Post>>& posts) {
    std::ofstream out(caminhoPosts);
    if (!out) {
        throw std::runtime_error("Nao foi possivel abrir arquivo de posts para escrita");
    }

    json j_array = json::array();
    for (const auto& post_ptr : posts) {
        j_array.push_back(*post_ptr);
    } 
    out << j_array.dump(4);
}

std::vector<std::shared_ptr<Post>> GerenciadorDados::carregarPosts() {
    std::ifstream in(caminhoPosts);
    if (!in) {
        return {};
    }

    json j_array;
    try {
        in >> j_array;
        if (!j_array.is_array() || j_array.empty()) {
            return {};
        }
        std::vector<std::shared_ptr<Post>> posts_carregados;
        for (const auto& j_post : j_array) {
            Post temp_post = j_post.get<Post>();
            posts_carregados.push_back(std::make_shared<Post>(temp_post));
        }
        return posts_carregados;
    } catch (...) {
        return {};
    }
}

void GerenciadorDados::salvarComentarios(const std::vector<std::pair<int, Comentario>>& lista) {
    std::ofstream out(caminhoComentarios);
    if (!out) {
        throw std::runtime_error("Nao foi possivel abrir arquivo de comentarios para escrita");
    }

    json j_array = json::array();
    for (const auto& par : lista) {
        j_array.push_back({
            {"post_id", par.first},
            {"comentario", par.second} 
        });
    }
    out << j_array.dump(4);
}

std::vector<std::pair<int, Comentario>> GerenciadorDados::carregarComentarios() {
    std::ifstream in(caminhoComentarios);
    if (!in) {
        return {};
    }

    std::vector<std::pair<int, Comentario>> listaSaida;
    json j_array;
    try {
        in >> j_array;
        if (!j_array.is_array() || j_array.empty()) {
            return {};
        }
        
        // Desfazemos o formato que criamos
        for (const auto& j_item : j_array) {
            int post_id = j_item.at("post_id").get<int>();
            Comentario c = j_item.at("comentario").get<Comentario>();
            listaSaida.emplace_back(post_id, c);
        }
        return listaSaida;
    } catch (...) {
        return {};
    }


    
}

std::vector<std::shared_ptr<Post>> GerenciadorDados::buscarPostsPorPalavrasChave(const std::vector<std::string>& palavrasChave) {
    std::vector<std::shared_ptr<Post>> todosPosts = carregarPosts();
    std::vector<std::shared_ptr<Post>> postsSuspeitos;

    for (const auto& post : todosPosts) {
        std::string conteudo = post->getConteudo();
        
        for (const auto& palavra : palavrasChave) {
            if (conteudo.find(palavra) != std::string::npos) {
                postsSuspeitos.push_back(post);
                break; 
        }
    }
} 
    return postsSuspeitos;
}
