#ifndef COMENTARIO_HPP
#define COMENTARIO_HPP

#include <string>
#include <stdexcept>

class Comentario {
private:
    int id;
    int idAutor;
    std::string texto;

public:
    Comentario(int id, int idAutor, const std::string& textoInicial);

    int getId() const;
    int getAutorId() const;
    std::string getTexto() const;
};

#endif
