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
    //std::string senha;
    std::string nickname;
    std::vector<int> seguidores;
    std::vector<int> seguindo;

public:
    //Usuario(int id, std::string nome, std::string email, std::string senha);
    Usuario(int id, std::string nome, std::string email);

    int getId() const;
    std::string getNome() const;
    std::string getNickname() const;

    int get_num_seguindo() const;

    void criarPost(const std::string& conteudo);
    void removerPost(int postId);
    void editarPerfil(const std::string& novoNome);
    void seguirUsuario(int idUsuario);
    void deixarDeSeguir(int idUsuario);
    void adicionarSeguidor(int idSeguidor);
    void removerSeguidor(int idSeguidor);
};

#endif
