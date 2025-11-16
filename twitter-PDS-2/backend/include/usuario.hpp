#ifndef USUARIO_HPP
#define USUARIO_HPP

#include <string>
#include <vector>
#include "post.hpp"
#include "nlohmann/json.hpp"

class Usuario {
protected:
    static int proximoId; 
    int id;

private:
    std::string nome;
    std::string email;

    std::vector<int> seguidores;
    std::vector<int> seguindo;

    friend void to_json(nlohmann::json& j, const Usuario& u);
    friend void from_json(const nlohmann::json& j, Usuario& u);

public:
    Usuario(std::string nome, std::string email);
    virtual ~Usuario() = default;

    int getId() const;
    std::string getNome() const;
    std::string getEmail() const;
    const std::vector<int>& getSeguidores() const;
    const std::vector<int>& getSeguindo() const;
    int getNumSeguindo() const;

    void editarPerfil(const std::string& novoNome, const std::string& novoEmail);

    void seguirUsuario(int idUsuario);
    void deixarDeSeguir(int idUsuario);
    void adicionarSeguidor(int idSeguidor);
    void removerSeguidor(int idSeguidor);

    virtual bool acessarDadosUsers() const = 0;
    virtual bool acessarSegurancaDigital() const = 0;
    virtual std::string nivelAcesso() const = 0;
};

#endif
