#include <iostream>
#include "sistema.hpp"
#include <clocale>

int main() {

    std::setlocale(LC_ALL, "Portuguese");

    try {
        GerenciadorDados gd("usuarios.json", "posts.json", "comentarios.json");
        Sistema sistema(gd);
        sistema.executar();
    }
    catch (const std::exception& e) {
        std::cout << "ERRO FATAL: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
