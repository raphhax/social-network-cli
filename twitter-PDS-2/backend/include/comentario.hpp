#ifndef COMENTARIO_HPP
#define COMENTARIO_HPP

#include <string>

class Comentario {
private:
    int id;
    int idAutor;
    std::string texto;

public:
    Comentario(int id, int idAutor, const std::string& texto);

    int getId() const;
    int getAutorId() const;
    std::string getTexto() const;
};

#endif
