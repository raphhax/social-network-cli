#include "usuarioAdm.hpp"

UsuarioAdm::UsuarioAdm(std::string nome, std::string email): Usuario(nome, email) {}

bool UsuarioAdm::acessarDadosUsers() const {
    return true;
}

bool UsuarioAdm::acessarSegurancaDigital() const {
    return false;
}

std::string UsuarioAdm::nivelAcesso() const {
    return "Administrador";
}

void UsuarioAdm::to_json(nlohmann::json& j) const {
    Usuario::to_json(j);
    j["type"] = "Admin";
}

void UsuarioAdm::from_json(const nlohmann::json& j) {
    Usuario::from_json(j);
}