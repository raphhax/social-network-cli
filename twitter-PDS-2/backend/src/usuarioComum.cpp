#include "usuarioComum.hpp"

UsuarioComum::UsuarioComum(std::string nome, std::string email): Usuario(nome, email) {}

bool UsuarioComum::acessarSegurancaDigital() const {
    return false;
}

bool UsuarioComum::acessarDadosUsers() const {
        return false;
}

std::string UsuarioComum::nivelAcesso() const {
    return "Usuario Comum";
}

void UsuarioComum::to_json(nlohmann::json& j) const {
    Usuario::to_json(j);
    j["type"] = "Comum";
}

void UsuarioComum::from_json(const nlohmann::json& j) {
    Usuario::from_json(j);
}