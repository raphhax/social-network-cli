#ifndef USUARIO_ADM_HPP
#define USUARIO_ADM_HPP

#include "usuario.hpp"

class UsuarioAdm : public Usuario {
public:
    UsuarioAdm(std::string nome, std::string email);

    bool acessarDadosUsers() const override;
    bool acessarSegurancaDigital() const override;
    std::string nivelAcesso() const override;
};

#endif
