#include "usuario.hpp"


//Usuario::Usuario(int id, std::string nome, std::string email, std::string senha)
//   : id(id), nome(nome), email(email), senha(senha) {}

Usuario::Usuario(int id, std::string nome, std::string email)
   : id(id), nome(nome), email(email) {}

int Usuario::getId() const { return id; }
std::string Usuario::getNome() const { return nome; } 
std::string Usuario::getNickname() const { return nickname; }


void Usuario::criarPost(const std::string& conteudo) {}
void Usuario::removerPost(int postId) {}
void Usuario::editarPerfil(const std::string& novoNome) {}
void Usuario::seguirUsuario(int idUsuario) {} 
void Usuario::deixarDeSeguir(int idUsuario) {}
void Usuario::adicionarSeguidor(int idSeguidor) {}
void Usuario::removerSeguidor(int idSeguidor) {}


int Usuario::get_num_seguindo() const {
    return 0; 
}