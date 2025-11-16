#ifndef USUARIO_COMUM_HPP
#define USUARIO_COMUM_HPP

#include "usuario.hpp"

class UsuarioComum : public Usuario {
public:
    UsuarioComum(std::string nome, std::string email);

    std::string nivelAcesso() const override;
};

#endif