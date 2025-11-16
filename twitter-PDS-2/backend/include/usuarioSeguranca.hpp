#ifndef USUARIO_SEGURANCA_HPP
#define USUARIO_SEGURANCA_HPP

#include "usuario.hpp"

class UsuarioSeguranca : public Usuario {
public:
    UsuarioSeguranca(std::string nome, std::string email);

    bool acessarDadosUsers() const override;
    bool acessarSegurancaDigital() const override;
    std::string nivelAcesso() const override;

    void to_json(nlohmann::json& j) const override;
    void from_json(const nlohmann::json& j) override;
};

#endif
