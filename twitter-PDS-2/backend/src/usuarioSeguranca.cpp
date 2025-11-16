#include "usuarioSeguranca.hpp"

UsuarioSeguranca::UsuarioSeguranca(std::string nome, std::string email): Usuario(nome, email) {}

bool UsuarioSeguranca::acessarSegurancaDigital() const {
    return true;
}

bool UsuarioSeguranca::acessarDadosUsers() const {
    return false; 
}

std::string UsuarioSeguranca::nivelAcesso() const {
    return "Usuario Seguranca";
}
