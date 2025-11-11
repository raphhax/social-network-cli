#include <cstdio>
#include <ctime>
#include <mutex>

#include <iostream>
#include <vector>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "autenticacao.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
// #include "doctest.h"

int main()
{

    std::string comando;
    bool ativo = 1;

    while (ativo)
    {
        std::cout << "\nComandos disponiveis: \n"
                  << std::endl;
        std::cout << "criar_post \nvisualizar_timeline \nalterar_perfil \nadd_curtida \nadd_comentario \nvisualizar_post \nfechar_programa" << std::endl;
        std::cout << "\nDigite o comando: ";
        std::cin >> comando;
        if (comando == "criar_post")
        {
            std::string tweet;
            std::cout << "Digite o seu Tweet: " << std::endl;
            std::cin.ignore();
            std::getline(std::cin, tweet);
        }
        else if (comando == "visualizar_timeline")
        {
            std::cout << "Visualizando timeline..." << std::endl;
        }
        else if (comando == "alterar_perfil")
        {
            std::string novo_nome;
            std::cout << "Digite o novo nome de usuario: " << std::endl;
            std::cin >> novo_nome;
            std::cout << "Alterando perfil para " << novo_nome << "..." << std::endl;
        }
        else if (comando == "add_curtida")
        {
            std::string id_post;
            std::cout << "Adicionando curtida..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;
        }
        else if (comando == "add_comentario")
        {
            std::string id_post;
            std::cout << "Adicionando comentario..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;
        }
        else if (comando == "visualizar_post")
        {
            std::string id_post;
            std::cout << "Visualizando post..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;
        }
        else if (comando == "fechar_programa")
        {
            std::cout << "Fechando programa..." << std::endl;
            ativo = false;
        }
        else
        {
            std::cout << "Comando Invalido" << std::endl;
        }
    }
    return 0;
}