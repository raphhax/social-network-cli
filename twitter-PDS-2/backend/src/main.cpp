#include <iostream>
#include "sistema.hpp"

int main() {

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
