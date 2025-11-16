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

void UsuarioSeguranca::to_json(nlohmann::json& j) const {
    Usuario::to_json(j); 
    j["type"] = "Seguranca"; 
}

void UsuarioSeguranca::from_json(const nlohmann::json& j) {
    Usuario::from_json(j);
}