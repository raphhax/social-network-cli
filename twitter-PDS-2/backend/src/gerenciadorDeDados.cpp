#include "gerenciadorDeDados.hpp"

GerenciadorDados::GerenciadorDados(const std::string& caminhoUsuarios, const std::string& caminhoPosts) {}
void GerenciadorDados::salvarUsuarios(const std::vector<Usuario>& usuarios) {}
std::vector<Usuario> GerenciadorDados::carregarUsuarios() { return {}; }
void GerenciadorDados::salvarPosts(const std::vector<Post>& posts) {}
std::vector<Post> GerenciadorDados::carregarPosts() { return {}; }