#ifndef POST_HPP
#define POST_HPP

#include <string>
#include <vector>
#include <stdexcept> 
#include <algorithm> 
#include "comentario.hpp"

class Post {
private:
    int id;
    int idAutor;
    std::string conteudo;
    std::vector<int> curtidas;
    std::vector<Comentario> comentarios;
    std::string dataHora;
    std::string censurar(const std::string& textoOriginal); 

public:
    Post(int id, int idAutor, const std::string& conteudo);

    int getId() const;
    int getAutorId() const;
    std::string getConteudo() const;
    std::vector<int> getCurtidas() const;
    std::vector<Comentario> getComentarios() const;
    std::string getData() const;
    int getContagemComentarios() const;

    void adicionarCurtida(int idUsuario);
    void removerCurtida(int idUsuario);
    void adicionarComentario(const Comentario& comentario);
    void removerComentario(int idComentario);
    int contarCurtidas() const;
};

#endif