#ifndef COMENTARIO_HPP
#define COMENTARIO_HPP

#include <string>
#include <stdexcept>

class Comentario {
private:
    int id;
    int idAutor;
    std::string texto;
    std::string censurar(const std::string& textoOriginal);

public:
    Comentario(int id, int idAutor, const std::string& texto);
    int getId() const;
    int getAutorId() const;
    std::string getTexto() const;
};

#endif
