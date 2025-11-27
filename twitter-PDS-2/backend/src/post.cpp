#include "post.hpp"
#include <algorithm> 
#include <stdexcept>
#include <string>
#include <ctime>

static const std::string palavroes[] = {
    "caralho", "porra", "pika", "pica", "merda", "bosta", "desgraça", "desgraca",
    "inferno", "buceta", "boceta", "puta", "puto", "arrombado", "arrombada",
    "foda", "fodase", "foda-se", "cu", "cusao", "cuzao", "cuzão", 
    "pau", "piroca", "cacete", "krl", "fdp", "viado", "viada", "bicha",
    "corno", "corna", "vadia", "vagabundo", "vagabunda", "imbecil", "idiota",
    "retardado", "retardada", "babaca", "otario", "otaria", "mongol",
    "xoxota", "grelo", "pentelho", "siririca", "punheta", "boquete",

    "Caralho", "Porra", "Pika", "Pica", "Merda", "Bosta", "Desgraça", "Desgraca",
    "Inferno", "Buceta", "Boceta", "Puta", "Puto", "Arrombado", "Arrombada",
    "Foda", "Fodase", "Foda-se", "Cu", "Cusao", "Cuzao", "Cuzão", 
    "Pau", "Piroca", "Cacete", "Krl", "Fdp", "Viado", "Viada", "Bicha",
    "Corno", "Corna", "Vadia", "Vagabundo", "Vagabunda", "Imbecil", "Idiota",
    "Retardado", "Retardada", "Babaca", "Otario", "Otaria", "Mongol",
    "Xoxota", "Grelo", "Pentelho", "Siririca", "Punheta", "Boquete",

    "CARALHO", "PORRA", "PIKA", "PICA", "MERDA", "BOSTA", "DESGRAÇA", "DESGRACA",
    "INFERNO", "BUCETA", "BOCETA", "PUTA", "PUTO", "ARROMBADO", "ARROMBADA",
    "FODA", "FODASE", "FODA-SE", "CU", "CUSAO", "CUZAO", "CUZÃO", 
    "PAU", "PIROCA", "CACETE", "KRL", "FDP", "VIADO", "VIADA", "BICHA",
    "CORNO", "CORNA", "VADIA", "VAGABUNDO", "VAGABUNDA", "IMBECIL", "IDIOTA",
    "RETARDADO", "RETARDADA", "BABACA", "OTARIO", "OTARIA", "MONGOL",
    "XOXOTA", "GRELO", "PENTELHO", "SIRIRICA", "PUNHETA", "BOQUETE"
};

static const int MAX_CHAR_POST = 280;
static const int MIN_CHAR_POST = 1;

std::string Post::censurar(const std::string& textoOriginal) {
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

Post::Post() : id(0), idAutor(0) {}

Post::Post(int id, int idAutor, const std::string& conteudo): id(id), idAutor(idAutor) 
{
    if (conteudo.empty() || conteudo.length() < MIN_CHAR_POST) {
        throw std::invalid_argument("O conteudo do post nao pode ser vazio.");
    }
    if (conteudo.length() > MAX_CHAR_POST) {
        throw std::invalid_argument("O post ultrapassou o limite de caracteres.");
    }
    this->conteudo = censurar(conteudo);

    std::time_t agora = std::time(nullptr);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&agora));
    this->dataHora = buf;
}

int Post::getId() const {
    return id;
}

int Post::getAutorId() const {
    return idAutor;
}

std::string Post::getConteudo() const {
    return conteudo;
}

int Post::contarCurtidas() const {
    return curtidas.size();
}

void Post::adicionarCurtida(int idUsuario) {
    auto it = std::find(curtidas.begin(), curtidas.end(), idUsuario);
    if (it != curtidas.end()) {
        throw std::invalid_argument("O usuario ja curtiu este post.");
    }
    curtidas.push_back(idUsuario);
}

void Post::removerCurtida(int idUsuario) {
    auto it = std::find(curtidas.begin(), curtidas.end(), idUsuario);
    if (it == curtidas.end()) {
        throw std::invalid_argument("O usuario nao curtiu este post.");
    }
    curtidas.erase(it);
}

void Post::adicionarComentario(const Comentario& comentario) {
    comentarios.push_back(comentario);
}

void Post::removerComentario(int idComentario) {
    auto it = std::find_if(comentarios.begin(), comentarios.end(),
                           [idComentario](const Comentario& c) {
                               return c.getId() == idComentario;
                           });
    if (it != comentarios.end()) {
        comentarios.erase(it);
    } else {
        throw std::invalid_argument("Comentario com ID " + std::to_string(idComentario) + " nao encontrado.");
    }
}

int Post::getContagemComentarios() const {
    return comentarios.size();
}

std::vector<int> Post::getCurtidas() const {
    return curtidas;
}

std::vector<Comentario> Post::getComentarios() const {
    return comentarios;
}

std::string Post::getData() const {
    return dataHora;
}

void to_json(nlohmann::json& j, const Post& p) {
    j = nlohmann::json{
        {"id", p.id},
        {"idAutor", p.idAutor},
        {"conteudo", p.conteudo},
        {"dataHora", p.dataHora},
        {"curtidas", p.curtidas},
        {"comentarios", p.comentarios} 
    };
}

void from_json(const nlohmann::json& j, Post& p) {
    j.at("id").get_to(p.id);
    j.at("idAutor").get_to(p.idAutor);
    j.at("conteudo").get_to(p.conteudo);
    j.at("dataHora").get_to(p.dataHora);
    j.at("curtidas").get_to(p.curtidas);
    j.at("comentarios").get_to(p.comentarios); 
}