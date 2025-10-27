#include "usuario.hpp"


Usuario::Usuario(int id, std::string nome, std::string email, std::string senha) {

}


int Usuario::getId() const { return 0; }
std::string Usuario::getNome() const { return ""; } 
std::string Usuario::getNickname() const { return ""; }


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