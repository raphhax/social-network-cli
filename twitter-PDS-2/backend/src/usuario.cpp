#include "../include/usuario.hpp"

int Usuario::proximoId = 1;

Usuario::Usuario(std::string nome, std::string email): id(proximoId++), nome(nome), email(email){}

int Usuario::getId() const { return id; }

std::string Usuario::getNome() const { return nome; }

std::string Usuario::getEmail() const { return email; }

void Usuario::setId(int novoId) {
    this->id = novoId; 
}

void Usuario::setSenha(const std::string& novaSenha) {
    this->senha = novaSenha;
}

const std::vector<int>& Usuario::getSeguidores() const {
    return seguidores;
}

const std::vector<int>& Usuario::getSeguindo() const {
    return seguindo;
}

int Usuario::getNumSeguindo() const {
    return seguindo.size();
}

void Usuario::editarPerfil(const std::string& novoNome, const std::string& novoEmail) {
    nome = novoNome;
    email = novoEmail;

}

void Usuario::seguirUsuario(int idUsuario) {
    if (std::find(seguindo.begin(), seguindo.end(), idUsuario) == seguindo.end()) {
        seguindo.push_back(idUsuario);
    }
}

void Usuario::deixarDeSeguir(int idUsuario) {
    seguindo.erase(std::remove(seguindo.begin(), seguindo.end(), idUsuario), seguindo.end());
}

void Usuario::adicionarSeguidor(int idSeguidor) {
    if (std::find(seguidores.begin(), seguidores.end(), idSeguidor) == seguidores.end()) {
        seguidores.push_back(idSeguidor);
    }
}

void Usuario::removerSeguidor(int idSeguidor) {
    seguidores.erase(std::remove(seguidores.begin(), seguidores.end(), idSeguidor), seguidores.end());
}

void Usuario::to_json(nlohmann::json& j) const {
    j = nlohmann::json{
        {"id", this->id},
        {"nome", this->nome},
        {"email", this->email},
        {"seguidores", this->seguidores},
        {"seguindo", this->seguindo}
    };
}

void Usuario::from_json(const nlohmann::json& j) {
    j.at("id").get_to(this->id);
    j.at("nome").get_to(this->nome);
    j.at("email").get_to(this->email);
    j.at("seguidores").get_to(this->seguidores);
    j.at("seguindo").get_to(this->seguindo);
}