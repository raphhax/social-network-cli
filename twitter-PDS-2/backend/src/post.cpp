#include "post.hpp"
#include <algorithm> // Adicionado para a função de censura

static const std::string palavroes[] = {"caralho", "porra"};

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

Post::Post(int id, int idAutor, const std::string& conteudo): id(id), idAutor(idAutor), conteudo(conteudo)
{}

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