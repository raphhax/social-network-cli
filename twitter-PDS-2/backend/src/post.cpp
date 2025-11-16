#include "post.hpp"
#include <algorithm> 
#include <stdexcept>
#include <string>
#include <ctime>

static const std::string palavroes[] = {
    "caralho", "porra", "pika", "merda", "bosta", "desgraça",
    "inferno", "buceta", "puta", "arrombado", "foda", "fodase"
};

static const int MAX_CHAR_POST = 280;
static const int MIN_CHAR_POST = 1;

std::string Post::censurar(const std::string& textoOriginal) {
    std::string resultado = textoOriginal;
    for (const auto& palavrao : palavroes) {
        size_t pos = resultado.find(palavrao);
        while (pos != std::string::npos) {
            resultado.replace(pos, palavrao.length(), std::string(palavrao.length(), '*'));
            pos = resultado.find(palavrao, pos + 1);
        }
    }
    return resultado;
}

Post::Post() : id(0), idAutor(0) {}

Post::Post(int id, int idAutor, const std::string& conteudo): id(id), idAutor(idAutor) 
{
    if (conteudo.empty() || conteudo.length() < MIN_CHAR_POST) {
        throw std::invalid_argument("O conteudo do post nao pode ser vazio.");
    }
    if (conteudo.length() > MAX_CHAR_POST) {
        throw std::invalid_argument("O post ultrapassou o limite de caracteres.");
    }
    this->conteudo = censurar(conteudo);

    std::time_t agora = std::time(nullptr);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&agora));
    this->dataHora = buf;
}

int Post::getId() const {
    return id;
}

int Post::getAutorId() const {
    return idAutor;
}

std::string Post::getConteudo() const {
    return conteudo;
}

int Post::contarCurtidas() const {
    return curtidas.size();
}

void Post::adicionarCurtida(int idUsuario) {
    // não pode adicionar curtida duplicada
    auto it = std::find(curtidas.begin(), curtidas.end(), idUsuario);
    if (it != curtidas.end()) {
        throw std::invalid_argument("O usuario ja curtiu este post.");
    }
    curtidas.push_back(idUsuario);
}

void Post::removerCurtida(int idUsuario) {
    auto it = std::find(curtidas.begin(), curtidas.end(), idUsuario);
    if (it == curtidas.end()) {
        throw std::invalid_argument("O usuario nao curtiu este post.");
    }
    curtidas.erase(it);
}

void Post::adicionarComentario(const Comentario& comentario) {
    comentarios.push_back(comentario);
}

void Post::removerComentario(int idComentario) {
    auto it = std::find_if(comentarios.begin(), comentarios.end(),
                           [idComentario](const Comentario& c) {
                               return c.getId() == idComentario;
                           });
    if (it != comentarios.end()) {
        comentarios.erase(it);
    } else {
        throw std::invalid_argument("Comentario com ID " + std::to_string(idComentario) + " nao encontrado.");
    }
}

int Post::getContagemComentarios() const {
    return comentarios.size();
}

std::vector<int> Post::getCurtidas() const {
    return curtidas;
}

std::vector<Comentario> Post::getComentarios() const {
    return comentarios;
}

std::string Post::getData() const {
    return dataHora;
}

void to_json(nlohmann::json& j, const Post& p) {
    j = nlohmann::json{
        {"id", p.id},
        {"idAutor", p.idAutor},
        {"conteudo", p.conteudo},
        {"dataHora", p.dataHora},
        {"curtidas", p.curtidas},
        {"comentarios", p.comentarios} // Isso funciona porque 'Comentario' agora fala JSON
    };
}

void from_json(const nlohmann::json& j, Post& p) {
    j.at("id").get_to(p.id);
    j.at("idAutor").get_to(p.idAutor);
    j.at("conteudo").get_to(p.conteudo);
    j.at("dataHora").get_to(p.dataHora);
    j.at("curtidas").get_to(p.curtidas);
    j.at("comentarios").get_to(p.comentarios); // Isso também funciona
}