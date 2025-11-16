#ifndef COMENTARIO_HPP
#define COMENTARIO_HPP

#include <string>
#include <stdexcept>
#include "nlohmann/json.hpp"

class Comentario {
private:
    int id;
    int idAutor;
    std::string texto;
    std::string censurar(const std::string& textoOriginal);

    friend void to_json(nlohmann::json& j, const Comentario& c);
    friend void from_json(const nlohmann::json& j, Comentario& c);

public:
    Comentario();
    Comentario(int id, int idAutor, const std::string& texto);
    Comentario(int id, int idAutor, const std::string& texto);
    int getId() const;
    int getAutorId() const;
    std::string getTexto() const;
};

#endif
