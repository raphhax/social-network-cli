#include "usuarioComum.hpp"

UsuarioComum::UsuarioComum(std::string nome, std::string email): Usuario(nome, email) {}

std::string UsuarioComum::nivelAcesso() const {
    return "Usuario Comum";
}

void UsuarioComum::to_json(nlohmann::json& j) const {
    Usuario::to_json(j);
    j["type"] = "Comum";
}

void UsuarioComum::from_json(const nlohmann::json& j) {
    // 1. Chama a função "mãe" (Usuario::from_json)
    Usuario::from_json(j);
    // (Não precisa fazer mais nada, o tipo já foi usado para criar)
}