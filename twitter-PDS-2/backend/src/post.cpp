#include "post.hpp"

Post::Post(int id, int idAutor, const std::string& conteudo) {
   
}

int Post::getId() const { return 0; }
int Post::getAutorId() const { return 0; }
std::string Post::getConteudo() const { return ""; } 
int Post::contarCurtidas() const { return 0; } 

void Post::adicionarCurtida(int idUsuario) {}
void Post::removerCurtida(int idUsuario) {}
void Post::adicionarComentario(const Comentario& comentario) {}
void Post::removerComentario(int idComentario) {}

int Post::getContagemComentarios() const {
    return 0; 
}