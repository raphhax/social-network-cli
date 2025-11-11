#include <cstdio>
#include <ctime>
#include <mutex>

#include <vector>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "autenticacao.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

int main()
{

    std::string comando;
    bool ativo = 1;

    while (ativo)
    {
        std::cout << "Comandos disponiveis: " << std::endl;
        std::cout << "criar_post \n visualizar_timeline \n alterar_perfil \n add_curtida \n add_comentario \n visualizar_post" << std::endl;
        std::cout << "Digite o comando: ";
        std::cin >> comando;
        if (comando == "criar_post")
        {
            std::cout << "Digite o seu Tweet: " << std::endl;
        }
        else if (comando == "visualizar_timeline")
        {
            std::cout << "Visualizando timeline..." << std::endl;
        }
        else if (comando == "alterar_perfil")
        {
            std::cout << "Digite o novo nome de usuario: " << std::endl;
        }
        else if (comando == "add_curtida")
        {
            std::cout << "Adicionando curtida..." << std::endl;
        }
        else if (comando == "add_comentario")
        {
            std::cout << "Adicionando comentario..." << std::endl;
        }
        else if (comando == "visualizar_post")
        {
            std::cout << "Visualizando post..." << std::endl;
        }
        else
        {
            std::cout << "Comando Invalido" << std::endl;
        }
    }
    return 0;
}