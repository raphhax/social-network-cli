#ifndef USUARIO_HPP
#define USUARIO_HPP

#include "nlohmann/json.hpp"
#include <string>
#include <vector>
#include "post.hpp"

class Usuario {
protected:
    static int proximoId; 
    int id;
    std::string nome;
    std::string email;
    
    std::vector<int> seguidores;
    std::vector<int> seguindo;

private:

public:
    std::string senha;
    void setId(int novoId);
    void setSenha(const std::string& novaSenha);
    static void atualizarProximoId(int novoId) {
        if (novoId >= proximoId) {
            proximoId = novoId + 1;
        }
    }

    Usuario() : id(proximoId++) {}

    Usuario(std::string nome, std::string email);
    virtual ~Usuario() = default;

    virtual void to_json(nlohmann::json& j) const;
    virtual void from_json(const nlohmann::json& j);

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