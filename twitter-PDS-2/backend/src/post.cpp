#include "post.hpp"
#include <algorithm> 
#include <stdexcept>

static const std::string palavroes[] = {"caralho", "porra", "pika", "merda", "bosta", "desgraça", "inferno", "buceta", "puta", "arrombado", "foda", "fodase"};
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

Post::Post(int id, int idAutor, const std::string& conteudo): id(id), idAutor(idAutor) {
    if (conteudo.empty() || conteudo.length() < MIN_CHAR_POST) {
        throw std::invalid_argument("O conteudo do post nao pode ser vazio.");
    }
    if (conteudo.length() > MAX_CHAR_POST) {
        throw std::invalid_argument("O post excedeu o limite de caracteres.");
    }
    this->conteudo = censurar(conteudo);
}



//int Post::getId() const { return 0; }
//int Post::getAutorId() const { return 0; }
//std::string Post::getConteudo() const { return ""; }
int Post::contarCurtidas() const { return 0; }

void Post::adicionarCurtida(int idUsuario) {}
void Post::removerCurtida(int idUsuario) {}
void Post::adicionarComentario(const Comentario& comentario) {}
void Post::removerComentario(int idComentario) {}

int Post::getContagemComentarios() const {
    return 0;
}

int Post::getId() const { return id; }
int Post::getAutorId() const { return idAutor; }
std::string Post::getConteudo() const { return conteudo; }