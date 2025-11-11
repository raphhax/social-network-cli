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
    int id_usuario;
    std::string nome_usuario;
    std::string email_usuario;
    std::cout << "Bem vindo ao Twitter PDS2!" << std::endl;
    std::cout << "Digite seu ID: " << std::endl;
    std::cin >> id_usuario;
    std::cout << "Digite seu nome: " << std::endl;
    std::cin >> nome_usuario;
    std::cout << "Digite seu email: " << std::endl;
    std::cin >> email_usuario;

    
    Timeline timeline(id_usuario);

    std::vector<Usuario> usuarios;
    Usuario usuarioTeste(id_usuario, nome_usuario, email_usuario);
    usuarios.push_back(usuarioTeste);
    std::vector<Post> posts;

    //Autenticador autenticador;
    //GerenciadorDeDados gerenciador;

    int idProxPost = 1;

    while (ativo)
    {
        std::cout << "\nComandos disponiveis: \n" << std::endl;
        std::cout << "criar_post \nvisualizar_timeline \nalterar_perfil \nadd_curtida \nadd_comentario \nvisualizar_post \nfechar_programa" << std::endl;
        std::cout << "\nDigite o comando: ";
        std::cin >> comando;
        if (comando == "criar_post")
        {
            int id_post = 0;
            std::string tweet;
            std::cout << "Digite o seu Tweet: " << std::endl;
            std::cin.ignore();
            std::getline(std::cin, tweet);

            try {
                // Cria post com ID único
                Post novoPost(idProxPost++, id_usuario, tweet);
                timeline.adicionarPost(novoPost);
                std::cout << "Post criado com sucesso! (ID: " << novoPost.getId() << ")\n";
            } catch (const std::exception& e) {
                std::cout << "Erro ao criar post: " << e.what() << "\n";
            }

        }
        else if (comando == "visualizar_timeline")
        {
            std::cout << "TIMELINE - @" << nome_usuario << std::endl;
            timeline.getPostsVisiveis();

        }
        else if (comando == "alterar_perfil")
        {
            std::string alteracao;
            int opcao_alteracao;
            bool continuarAlteracao = true;
            while(continuarAlteracao){
                std::cout << "Digite a alteracao desejada: \n" << std::endl;
                std::cout << "1) Nome" << std::endl;
                std::cout << "2) Email" << std::endl;
                std::cout << "3) Voltar" << std::endl;
                std::cout << "/nSELECIONAR(1,2,3):  " << std::endl;

                if(opcao_alteracao == 1){
                    std::cout << "Novo nome: " << std::endl;
                    std::cin >> alteracao;
                    //usuarioTeste.setNome(alteracao); add seters no arquivo do usuario p alterar nome e email
                }else if(opcao_alteracao == 2){
                    std::cout << "Novo email: " << std::endl;
                    std::cin >> alteracao;
                }else if(opcao_alteracao == 3){
                    std::cout << "Voltando pagina..." << std::endl;
                    continuarAlteracao = false;
                }else{
                    std::cout << "OPCAO INVALIDA!" << std::endl;
                }
            }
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