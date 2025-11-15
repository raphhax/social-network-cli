#ifndef AUTENTICADOR_HPP
#define AUTENTICADOR_HPP

#include <string>
#include "usuario.hpp"
#include "gerenciadorDeDados.hpp"

class Autenticador {
private:
    Usuario* usuarioLogado;

public:
    Autenticador();

    bool verificarLogin() const;
    bool realizarLogin(const std::string& email, std::vector<Usuario>& usuarios);
    void logout();
    Usuario* getUsuarioLogado();
};

#endif
