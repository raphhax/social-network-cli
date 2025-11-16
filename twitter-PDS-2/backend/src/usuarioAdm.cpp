#include "usuarioAdm.hpp"

UsuarioAdm::UsuarioAdm(std::string nome, std::string email): Usuario(nome, email) {}

bool UsuarioAdm::acessarDadosUsers() const {
    return true;
}

bool UsuarioAdm::acessarSegurancaDigital() const {
    return true;
}

std::string UsuarioAdm::nivelAcesso() const {
    return "Administrador";
}
