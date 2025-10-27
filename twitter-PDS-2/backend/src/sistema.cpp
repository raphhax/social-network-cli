#include "sistema.hpp"

Sistema::Sistema() : gerenciador("data/usuarios.csv", "data/posts.csv") {
}

void Sistema::registrarUsuario(const std::string& nome, const std::string& email, const std::string& senha) {}
void Sistema::login(const std::string& email, const std::string& senha) {}
void Sistema::logout() {}
void Sistema::criarPost(const std::string& conteudo) {}
void Sistema::deletarPost(int postId) {}
void Sistema::carregarPosts() {}
void Sistema::curtirPost(int postId) {}
void Sistema::comentarPost(int postId, const std::string& texto) {}
void Sistema::removerComentario(int postId, int comentarioId) {}
void Sistema::carregarDados() {}
void Sistema::salvarDados() {}
void Sistema::mostrarTimelineGlobal() {}
void Sistema::mostrarTimelineSeguindo() {}