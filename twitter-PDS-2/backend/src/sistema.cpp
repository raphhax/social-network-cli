#include "sistema.hpp"
#include <iostream>

Sistema::Sistema(GerenciadorDados gd) : gerenciador(std::move(gd))
{
    this->carregarDados(); 
}

Sistema::Sistema() : gerenciador("usuarios.json", "posts.json", "comentarios.json")
{
    this->carregarDados(); 
}

Sistema::~Sistema() {
    this->salvarDados(); 
}


void Sistema::carregarDados() {
    usuarios = gerenciador.carregarUsuarios();
    
    for (const auto& u_ptr : usuarios) {
        Usuario::atualizarProximoId(u_ptr->getId()); 
    }

    auto posts = gerenciador.carregarPosts();
    for (auto& p : posts) {
        timeline.addPost(p);
        
        if (p->getId() >= idProxPost) {
            idProxPost = p->getId() + 1;
        }
    }
    
    auto comentarios = gerenciador.carregarComentarios();
    for (const auto& par : comentarios) {
        int idPostAlvo = par.first;
        Comentario comm = par.second;
    
        std::shared_ptr<Post> postAlvo = timeline.getPost(idPostAlvo);
        if (postAlvo != nullptr) {
            postAlvo->adicionarComentario(comm);
        }
    }
}

void Sistema::salvarDados() {
    gerenciador.salvarUsuarios(usuarios);
    gerenciador.salvarPosts(timeline.getAllPosts());
    
    std::vector<std::pair<int, Comentario>> listaComentarios;
    for(const auto& post : timeline.getAllPosts()) {
        for(const auto& com : post->getComentarios()) {
            listaComentarios.push_back({post->getId(), com});
        }
    }
    gerenciador.salvarComentarios(listaComentarios);
}

int Sistema::menuInicial() {
    int opcaoAcesso;
    std::cout << "Bem vindo ao Twitter PDS2!\n";
    do {
        std::cout << "Selecione o seu tipo de acesso:\n";
        std::cout << "1 - Usuario Comum\n";
        std::cout << "2 - Usuario Administrador\n";
        std::cout << "3 - Usuario de Segurança\n";
        std::cout << "Opcao: ";
        std::cin >> opcaoAcesso;
    } while (opcaoAcesso < 1 || opcaoAcesso > 3);
    return opcaoAcesso;
}

std::string Sistema::menuComandos() {
    limparTela();
    std::string comando;
    std::cout << "\nComandos disponiveis:\n";
    std::cout << "- criar_post\n- visualizar_timeline\n- alterar_perfil\n";
    std::cout << "- add_curtida\n- add_comentario\n- visualizar_post\n";
    std::cout << "- visualizar_usuarios\n- diagnostico_seguranca\n";
    std::cout << "- seguir_usuario\n- deletar_post\n"; 
    std::cout << "- meu_perfil\n";
    std::cout << "- fechar_programa\n\n";
    std::cout << "Digite o comando: ";
    std::cin >> comando;
    return comando;
}

void Sistema::registrarUsuario(int tipo, const std::string &nome, const std::string &email) {
    if (tipo == 1) usuarios.push_back(std::make_shared<UsuarioComum>(nome, email));
    else if (tipo == 2) usuarios.push_back(std::make_shared<UsuarioAdm>(nome, email));
    else if (tipo == 3) usuarios.push_back(std::make_shared<UsuarioSeguranca>(nome, email));

    idUsuarioAtivo = usuarios.back()->getId();
    timeline = Timeline(idUsuarioAtivo);
    salvarDados(); 
}

std::shared_ptr<Usuario> Sistema::verificarUsuario(const std::string& nome) {
    for (const auto& u_ptr : usuarios) {
        if (u_ptr->getNome() == nome) {
            return u_ptr; 
        }
    }
    return nullptr; 
}

void Sistema::iniciarSessao() {
    std::cout << "\n--- BEM VINDO AO TWITTER PDS2 ---\n";
    std::cout << "Digite seu nome de usuario (username): @";
    std::string nome;
    std::cin >> nome;
    
    std::shared_ptr<Usuario> usuarioEncontrado = verificarUsuario(nome);
    
    if (usuarioEncontrado != nullptr) {
        std::cout << "Bem vindo de volta, @" << nome << "!\n";
        idUsuarioAtivo = usuarioEncontrado->getId();
        timeline = Timeline(idUsuarioAtivo); 
        
        auto posts = gerenciador.carregarPosts();
        for (auto& p : posts) {
            timeline.addPost(p);
        }
    } else {
        std::cout << "Usuario @" << nome << " nao encontrado. Vamos criar sua conta.\n";
        std::cout << "Digite seu email: ";
        std::string email;
        std::cin >> email;

        int tipo = menuInicial(); 
        registrarUsuario(tipo, nome, email); 
        std::cout << "Conta criada com sucesso!\n";
    }
}

void Sistema::executar() {
    iniciarSessao(); 

    bool ativo = true;
    while (ativo) {
        std::string comando = menuComandos();

        if (comando == "criar_post") criarPost();
        else if (comando == "visualizar_timeline") visualizarTimeline();
        else if (comando == "alterar_perfil") alterarPerfil();
        else if (comando == "add_curtida") addCurtida();
        else if (comando == "add_comentario") addComentario();
        else if (comando == "visualizar_post") visualizarPost();
        else if (comando == "visualizar_usuarios") visualizarUsuarios();
        else if (comando == "diagnostico_seguranca") diagnosticoSeguranca();
        else if (comando == "seguir_usuario") seguirUsuario();
        else if (comando == "deletar_post") deletarPost();
        else if (comando == "meu_perfil") verPerfil();
        else if (comando == "fechar_programa") {
            std::cout << "Fechando o Twitter..." << std::endl;
            ativo = false;
        }
        else {
            std::cout << "Comando invalido." << std::endl;
        }
        if (ativo) {
            esperarEnter();
        }
    }
}

int Sistema::lerInteiroSeguro(const std::string& mensagem) {
    int valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor) {
            std::cin.ignore();
            return valor;
        } else {
            std::cout << "Entrada invalida. Por favor, digite um numero inteiro.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n'); 
        }
    }
}

void Sistema::buscarPalavrasChave() {
    std::cout << "Digite a palavra-chave para buscar nos posts: ";
    std::string termo;
    std::cin >> termo;

    std::cout << "\n--- RESULTADOS DA BUSCA ---\n";
    bool encontrou = false;
    for (const auto& p : timeline.getAllPosts()) {
        if (p->getConteudo().find(termo) != std::string::npos) {
            std::cout << "Post ID " << p->getId() << " (@" << p->getAutorId() << "): " << p->getConteudo() << "\n";
            encontrou = true;
        }
    }

    if (!encontrou) {
        std::cout << "Nenhum post encontrado com a palavra '" << termo << "'.\n";
    }
    std::cout << "---------------------------\n";
}

void Sistema::criarPost() {
    std::cin.ignore();
    std::string texto;
    std::cout << "Digite o texto do Tweet:" << std::endl;
    std::getline(std::cin, texto);

    auto novoPost = std::make_shared<Post>(idProxPost++, idUsuarioAtivo, texto);

    timeline.addPost(novoPost);
    gerenciador.salvarPosts(timeline.getAllPosts());

    std::cout << "Post criado com sucesso! (ID: " << novoPost->getId() << " ) " << std::endl;
}

void Sistema::visualizarTimeline() {
    std::cout << "\n--- TIMELINE ---\n";
    const auto &posts = timeline.getAllPosts();

    if (posts.empty()) {
        std::cout << "Ainda nao existem posts.\n";
        return;
    }

    for (const auto &p : posts) {
        std::cout << "---------------------\n";
        std::cout << "(ID: " << p->getId() << ") @" << getNomePeloId(p->getAutorId()) << " [" << p->getData() << " ]" << ":\n";
        std::cout << p->getConteudo() << "\n";
        std::cout << "Likes: " << p->contarCurtidas() << " | Coments: " << p->getContagemComentarios() << "\n";
    }
    std::cout << "---------------------\n";
}

void Sistema::alterarPerfil() {
    std::shared_ptr<Usuario> usuarioAtivo = nullptr;
    for (auto& u : usuarios) {
        if (u->getId() == idUsuarioAtivo) {
            usuarioAtivo = u;
            break;
        }
    }

    if (!usuarioAtivo) {
        std::cout << "Erro: Usuário atual não encontrado.\n";
        return;
    }

    int opcao = 0;
    std::string alteracao;

    while (true) {
        std::cout << "\nAlterar Perfil:\n1) Nome\n2) Email\n3) Voltar\nOpcao: ";
        std::cin >> opcao;

        if (opcao == 1) {
            std::cout << "Novo nome: ";
            std::cin >> alteracao;
            usuarioAtivo->editarPerfil(alteracao, usuarioAtivo->getEmail());
            std::cout << "Nome alterado!\n";
            gerenciador.salvarUsuarios(usuarios);
        }
        else if (opcao == 2) {
            std::cout << "Novo email: ";
            std::cin >> alteracao;
            usuarioAtivo->editarPerfil(usuarioAtivo->getNome(), alteracao);
            std::cout << "Email alterado!\n";
            gerenciador.salvarUsuarios(usuarios);
        }
        else if (opcao == 3) {
            return;
        }
        else {
            std::cout << "Opcao invalida!\n";
        }
    }
}

void Sistema::addCurtida() {
    int idPost;
    std::cout << "Digite o ID do post para curtir: ";
    std::cin >> idPost;

    for (auto &p : timeline.getAllPosts()) {
        if (p->getId() == idPost) {
            try {
                p->adicionarCurtida(idUsuarioAtivo);
                std::cout << "Curtida adicionada!" << std::endl;
                gerenciador.salvarPosts(timeline.getAllPosts());
            } catch (const std::exception& e) {
                std::cout << "Erro: " << e.what() << std::endl;
            }
            return;
        }
    }
    std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
}

void Sistema::addComentario() {
    int idPost;
    std::cout << "Digite o ID do post para comentar: ";
    std::cin >> idPost;

    std::shared_ptr<Post> post = timeline.getPost(idPost);

    if (post != nullptr) {
        std::cin.ignore(); 
        std::string texto;
        std::cout << "Digite seu comentario: ";
        std::getline(std::cin, texto);
        
        try {
            int idComentario = post->getContagemComentarios() + 1; 
            
            Comentario novoComentario(idComentario, idUsuarioAtivo, texto);
            post->adicionarComentario(novoComentario);
            
            std::cout << "Comentario adicionado!\n";
            gerenciador.salvarPosts(timeline.getAllPosts());
        } catch (const std::exception& e) {
            std::cout << "Erro ao comentar: " << e.what() << std::endl;
        }
    } else {
        std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
    }
}

void Sistema::visualizarPost() {
    int idPost;
    std::cout << "Digite o ID do post para visualizar: ";
    std::cin >> idPost;
    std::shared_ptr<Post> post = timeline.getPost(idPost);
    if (post != nullptr) {
        std::cout << "\n--- POST (ID: " << post->getId() << ") ---\n";
        std::cout << "Autor: @" << getNomePeloId(post->getAutorId()) << std::endl;
        std::cout << "Texto: " << post->getConteudo() << std::endl;
        std::cout << "Curtidas: " << post->contarCurtidas() << "\n";
        
        std::cout << "Comentarios (" << post->getContagemComentarios() << "):\n";
        if (post->getContagemComentarios() == 0) {
            std::cout << "  (Nenhum comentario)\n";
        } else {
            for (const auto& c : post->getComentarios()) {
                std::cout << "  > @" << getNomePeloId(c.getAutorId()) << ": " << c.getTexto() << "\n";
            }
        }
        std::cout << "---------------------\n";
        return;
    }
    std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
}

void Sistema::visualizarUsuarios() {
    std::cout << "\n--- LISTA DE USUARIOS (ADM) ---\n";
    int quantUser = 0;
    for (const auto &u : usuarios) {
        std::cout << "ID: " << u->getId() << " - Nome: @" << u->getNome() 
                  << " - Email: " << u->getEmail() 
                  << " - Seguidores: " << u->getNumSeguindo() << std::endl;
        quantUser++;
    }
    if (quantUser == 0)
        std::cout << "Sem usuarios cadastrados." << std::endl;
}

void Sistema::diagnosticoSeguranca() {
    if (usuarios.empty()) {
        std::cout << "Sem usuarios cadastrados." << std::endl;
        return;
    }
    std::cout << "\n--- DIAGNOSTICO DE SEGURANCA ---\n";

    int postsCensurados = 0;

    for (const auto &p : timeline.getAllPosts()) {
        if (p->getConteudo().find('*') != std::string::npos) {
            std::cout << "Post ID: " << p->getId()
                      << " (Autor: " << p->getAutorId()
                      << ") contem linguagem inapropriada." << std::endl;
            std::cout << "   Conteudo: " << p->getConteudo() << std::endl;
            postsCensurados++;
        }
    }
    if (postsCensurados == 0) {
        std::cout << "Nenhum post censurado encontrado." << std::endl;
    }
    std::cout << "\n";
}

void Sistema::seguirUsuario() {
    std::cout << "\n--- SEGUIR USUARIO ---\n";
    std::cout << "Digite o @username de quem voce quer seguir: ";
    std::string nomeAlvo;
    std::cin >> nomeAlvo;

    std::shared_ptr<Usuario> eu = nullptr;
    for (auto& u : usuarios) {
        if (u->getId() == idUsuarioAtivo) {
            eu = u;
            break;
        }
    }
    if (eu == nullptr) {
        std::cout << "Erro: Sessao invalida (voce nao foi encontrado).\n";
        return;
    }

    std::shared_ptr<Usuario> alvo = verificarUsuario(nomeAlvo);

    if (alvo == nullptr) {
        std::cout << "Usuario @" << nomeAlvo << " nao encontrado.\n";
        return;
    }
    if (eu->getId() == alvo->getId()) {
        std::cout << "Voce nao pode seguir a si mesmo.\n";
        return;
    }
    const auto& seguindo = eu->getSeguindo();
    bool jaSegue = false;
    for (int id : seguindo) {
        if (id == alvo->getId()) {
            jaSegue = true;
            break;
        }
    }
    if (jaSegue) {
        std::cout << "Voce ja segue @" << nomeAlvo << ".\n";
        return;
    }
    eu->seguirUsuario(alvo->getId());       
    alvo->adicionarSeguidor(eu->getId());   
    std::cout << "Sucesso! Agora voce esta seguindo @" << nomeAlvo << ".\n";
    gerenciador.salvarUsuarios(usuarios);
}

void Sistema::verPerfil() {
    std::shared_ptr<Usuario> eu = nullptr;
    for (auto& u : usuarios) {
        if (u->getId() == idUsuarioAtivo) {
            eu = u;
            break;
        }
    }
    if (eu == nullptr) return;

    std::cout << "\n================ MEU PERFIL ================\n";
    std::cout << "Nome: @" << eu->getNome() << "\n";
    std::cout << "Email: " << eu->getEmail() << "\n";
    std::cout << "Meu ID: " << eu->getId() << "\n";
    std::cout << "--------------------------------------------\n";
    
    std::cout << "Seguidores: " << eu->getSeguidores().size() << "\n";
    std::cout << "Seguindo:   " << eu->getSeguindo().size() << "\n";
    
    std::cout << "\n--- PESSOAS QUE EU SIGO ---\n";
    if (eu->getSeguindo().empty()) {
        std::cout << "(Voce nao segue ninguem)\n";
    } else {
        for (int idSeguido : eu->getSeguindo()) {
            bool encontrado = false;
            for (const auto& u : usuarios) {
                if (u->getId() == idSeguido) {
                    std::cout << "> @" << u->getNome() << "\n";
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) {
                std::cout << "> (Usuario deletado ou desconhecido - ID: " << idSeguido << ")\n";
            }
        }
    }
    std::cout << "============================================\n";
}

void Sistema::esperarEnter() {
    std::cout << "\nPressione ENTER para continuar...";
    std::cin.ignore(10000, '\n'); 
    std::cin.get(); 
}

void Sistema::limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

std::string Sistema::getNomePeloId(int idUsuario) {
    for (const auto& u : usuarios) {
        if (u->getId() == idUsuario) {
            return u->getNome();
        }
    }
    return "Desconhecido"; 
}

void Sistema::deletarPost() {
    std::cout << "\n--- DELETAR POST ---\n";
    std::cout << "Digite o ID do post que deseja deletar: ";
    int idPost;
    
    if (!(std::cin >> idPost)) {
        std::cout << "Entrada invalida.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }
    std::cin.ignore(); 

    std::shared_ptr<Post> post = timeline.getPost(idPost);
    
    if (post == nullptr) {
        std::cout << "Post nao encontrado.\n";
        return;
    }

    std::shared_ptr<Usuario> eu = nullptr;
    for(auto& u : usuarios) {
        if(u->getId() == idUsuarioAtivo) {
            eu = u;
            break;
        }
    }

    if (!eu) return; 

    bool ehDono = (post->getAutorId() == idUsuarioAtivo);
    
    std::string nivel = eu->nivelAcesso();
    bool ehAdmin = (nivel == "Admin" || nivel == "Administrador");

    if (ehDono || ehAdmin) {
        if (timeline.removePost(idPost)) {
            std::cout << "Post deletado com sucesso!\n";
            
            gerenciador.salvarPosts(timeline.getAllPosts());
        } else {
            std::cout << "Erro interno ao remover post.\n";
        }
    } else {
        std::cout << "ERRO: Voce nao tem permissao para deletar este post.\n";
    }
}