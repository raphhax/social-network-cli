#include "comentario.hpp"
#include <algorithm>
#include "nlohmann/json.hpp"

static const std::string palavroes[] = {"caralho", "porra", "pika", "merda", "bosta", "desgraça", "inferno", "buceta", "puta", "arrombado", "foda", "fodase"};

Comentario::Comentario() : id(0), idAutor(0) {}

Comentario::Comentario(int id, int idAutor, const std::string& texto)
    : id(id), idAutor(idAutor) 
{
    if (texto.empty()) {
        throw std::invalid_argument("Texto do comentario nao pode ser vazio");
    }
    this->texto = censurar(texto);
}

int Comentario::getId() const { return id; }
int Comentario::getAutorId() const { return idAutor; }
std::string Comentario::getTexto() const { return texto; }
std::string Comentario::censurar(const std::string& textoOriginal) {
    std::string resultado = textoOriginal;
    for (const auto& palavrao : palavroes) {
        size_t pos = resultado.find(palavrao);
        while (pos != std::string::npos) {
            resultado.replace(pos, palavrao.length(), std::string(palavrao.length(), '*'));
            pos = resultado.find(palavrao, pos + 1);
        }
    }
    return resultado;
}

void to_json(nlohmann::json& j, const Comentario& c) {
    j = nlohmann::json{
        {"id", c.id},
        {"idAutor", c.idAutor},
        {"texto", c.texto}
    };
}

void from_json(const nlohmann::json& j, Comentario& c) {
    j.at("id").get_to(c.id);
    j.at("idAutor").get_to(c.idAutor);
    j.at("texto").get_to(c.texto);
}