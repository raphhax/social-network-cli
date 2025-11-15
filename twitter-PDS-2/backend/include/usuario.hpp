#ifndef USUARIO_HPP
#define USUARIO_HPP

#include <string>
#include <vector>
#include "post.hpp"

class Usuario {
private:
    int id;
    std::string nome;
    std::string email;

    std::vector<int> seguidores;
    std::vector<int> seguindo;

public:
    Usuario(int id, std::string nome, std::string email);

    int getId() const;
    std::string getNome() const;
    std::string getEmail() const;
    const std::vector<int>& getSeguidores() const;
    const std::vector<int>& getSeguindo() const;
    int getNumSeguindo() const;

    void Usuario::editarPerfil(const std::string& novoNome, const std::string& novoEmail) {}

    void seguirUsuario(int idUsuario);
    void deixarDeSeguir(int idUsuario);
    void adicionarSeguidor(int idSeguidor);
    void removerSeguidor(int idSeguidor);
};

#endif
