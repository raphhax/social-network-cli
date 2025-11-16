#include "usuarioSeguranca.hpp"

UsuarioSeguranca::UsuarioSeguranca(std::string nome, std::string email): Usuario(nome, email) {}

bool UsuarioSeguranca::acessarSegurancaDigital() const {
    return true;
}

std::string UsuarioSeguranca::nivelAcesso() const {
    return "Usuario Seguranca";
}
