#ifndef USUARIO_COMUM_HPP
#define USUARIO_COMUM_HPP

#include "usuario.hpp"

class UsuarioComum : public Usuario {
public:
    UsuarioComum(std::string nome, std::string email);

    bool acessarDadosUsers() const override {
        return false;
    }

    bool acessarSegurancaDigital() const override {
        return false;
    }

    std::string nivelAcesso() const override;
};

#endif