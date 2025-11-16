#include <cstdio>
#include <ctime>
#include <mutex>

#include <iostream>
#include <vector>
#include <memory>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "autenticacao.hpp"
#include "usuarioComum.hpp"
#include "usuarioAdm.hpp"
#include "usuarioSeguranca.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
// #include "doctest.h"

int main()
{

    std::string comando;
    bool ativo = 1;
    int opcaoAcesso;
    std::string nome_usuario;
    std::string email_usuario;

    std::cout << "Bem vindo ao Twitter PDS2!" << std::endl;
    do{
        std::cout << "Selecione o seu tipo de acesso: " << std::endl;
        std::cout << "1- User Comum\n2- User Adm\n3- User Seguranca" << std::endl;
        std::cout << "Opcao: ";
        std::cin >> opcaoAcesso;
    }while(opcaoAcesso < 1 || opcaoAcesso > 3);

    std::vector<std::unique_ptr<Usuario>> usuarios;
    
    std::cout << "Digite seu nome: " << std::endl;
    std::cin >> nome_usuario;
    std::cout << "Digite seu email: " << std::endl;
    std::cin >> email_usuario;

    if(opcaoAcesso == 1){
        usuarios.push_back(std::make_unique<UsuarioComum>(nome_usuario, email_usuario));
    }
    else if(opcaoAcesso == 2){
        usuarios.push_back(std::make_unique<UsuarioAdm>(nome_usuario, email_usuario));
    }
    else if(opcaoAcesso == 3){
        usuarios.push_back(std::make_unique<UsuarioSeguranca>(nome_usuario, email_usuario));
    }
    int id_usuario = usuarios.back()->getId();

    Timeline timeline(id_usuario);

    std::vector<Post> posts;

    //Autenticador autenticador;
    //GerenciadorDeDados gerenciador;

    int idProxPost = 1;

    while (ativo)
    {
        std::cout << "\nComandos disponiveis: \n" << std::endl;
        std::cout << "- criar_post \n- visualizar_timeline \n- alterar_perfil \n- add_curtida \n- add_comentario \n- visualizar_post \n- visualizar_usuarios\n- diagnostico_seguranca\n- fechar_programa" << std::endl;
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
        else if(comando == "alterar_perfil")
        {
            std::string alteracao;
            int opcao_alteracao = 0;
            bool continuarAlteracao = true;
            while(continuarAlteracao){
                std::cout << "\nDigite a alteracao desejada: \n" << std::endl;
                std::cout << "1) Nome" << std::endl;
                std::cout << "2) Email" << std::endl;
                std::cout << "3) Voltar" << std::endl;
                std::cout << "\nSELECIONAR(1,2,3):  ";
                std::cin >> opcao_alteracao;

                if(opcao_alteracao == 1){
                    std::cout << "Novo nome: ";
                    std::cin >> alteracao;
                    nome_usuario = alteracao;
                    //usuarioTeste.setNome(alteracao); add seters no arquivo do usuario p alterar nome e email
                }else if(opcao_alteracao == 2){
                    std::cout << "Novo email: ";
                    std::cin >> alteracao;
                    email_usuario = alteracao;
                }else if(opcao_alteracao == 3){
                    std::cout << "Voltando pagina...";
                    continuarAlteracao = false;
                }else{
                    std::cout << "OPCAO INVALIDA!" << std::endl;
                }
            }
        }
        else if(comando == "add_curtida")
        {
            std::string id_post;
            std::cout << "Adicionando curtida..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;

            bool encontrado = false;
            /*
            for (auto &post : posts) {
                if (post.getId() == id_post) {
                    post.adicionarCurtida(id_usuario); 
                    std::cout << "Curtida adicionada com sucesso - post " << id_post << std::endl;
                    encontrado = true;
                    break; 
                }
            }
            */
            if (!encontrado){
                std::cout << "Post com ID " << id_post << " não encontrado.\n";
            }

        }

        else if(comando == "add_comentario")
        {
            std::string id_post;
            std::cout << "Adicionando comentario..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;
        }
        else if(comando == "visualizar_post")
        {
            std::string id_post;
            std::cout << "Visualizando post..." << std::endl;
            std::cout << "Digite o ID do post: ";
            std::cin >> id_post;
        }
        else if(comando == "visualizar_usuarios")
        {
            
        }
        else if(comando == "diagnostico_seguranca")
        {
            
        }
        else if(comando == "fechar_programa")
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