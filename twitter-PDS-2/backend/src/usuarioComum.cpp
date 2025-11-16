#include "usuarioComum.hpp"

UsuarioComum::UsuarioComum(std::string nome, std::string email): Usuario(nome, email) {}

std::string UsuarioComum::nivelAcesso() const {
    return "Usuario Comum";
}
