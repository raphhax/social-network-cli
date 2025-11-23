#include "sistema.hpp"
#include <iostream>
#include <limits>      
#include <stdexcept>   

Sistema::Sistema(GerenciadorDados gd) : gerenciador(std::move(gd))
{
    
    try {
        usuarios = gerenciador.carregarUsuarios();

        if (usuarios.empty()) {
            std::cout << "Aviso: Nenhum usuario encontrado no arquivo. "
                      << "O sistema iniciara sem usuarios carregados.\n";
        }
    }
    catch (const std::exception &e) {
        std::cout << "Erro ao carregar usuarios: " << e.what() << "\n"
                  << "Iniciando o sistema com lista de usuarios vazia.\n";
        usuarios.clear();
    }

    
    try {
        auto posts = gerenciador.carregarPosts();

        if (posts.empty()) {
            std::cout << "Aviso: Nenhum post encontrado. Timeline iniciada vazia.\n";
        }

        for (auto &p : posts) {
            if (p == nullptr) {
                std::cout << "Aviso: Post nulo encontrado e ignorado durante o carregamento.\n";
                continue;
            }

            try {
                timeline.addPost(p);
            }
            catch (const std::exception &e) {
                std::cout << "Erro ao adicionar post na timeline: " << e.what() << "\n";
            }
        }
    }
    catch (const std::exception &e) {
        std::cout << "Erro ao carregar posts: " << e.what() << "\n"
                  << "Timeline iniciada vazia.\n";
    }
}

int Sistema::menuInicial()
{
    int opcaoAcesso;

    std::cout << "Bem vindo ao Twitter PDS2!\n";

    while (true)
    {
        std::cout << "Selecione o seu tipo de acesso:\n";
        std::cout << "1 - Usuario Comum\n";
        std::cout << "2 - Usuario Administrador\n";
        std::cout << "3 - Usuario de Seguranca\n";
        std::cout << "Opcao: ";

        std::cin >> opcaoAcesso;

        if (std::cin.fail())
        {
            std::cin.clear();                   
            std::cin.ignore(10000, '\n');       
            std::cout << "Entrada invalida! Digite um numero entre 1 e 3.\n\n";
            continue;                            
        }

        
        if (opcaoAcesso < 1 || opcaoAcesso > 3)
        {
            std::cout << "Opcao invalida! Escolha 1, 2 ou 3.\n\n";
            continue;
        }


        return opcaoAcesso;
    }
}

std::string Sistema::menuComandos()
{
    std::string comando;

    while (true)
    {
        std::cout << "\nComandos disponiveis:\n";
        std::cout << "- criar_post\n";
        std::cout << "- visualizar_timeline\n";
        std::cout << "- alterar_perfil\n";
        std::cout << "- add_curtida\n";
        std::cout << "- add_comentario\n";
        std::cout << "- visualizar_post\n";
        std::cout << "- visualizar_usuarios\n";
        std::cout << "- diagnostico_seguranca\n";
        std::cout << "- buscar_palavras_chave\n";
        std::cout << "- fechar_programa\n\n";
        std::cout << "Digite o comando: ";

        std::cin >> comando;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida! Tente novamente.\n\n";
            continue;
        }

        
        if (comando.empty())
        {
            std::cout << "Comando nao pode ser vazio! Tente novamente.\n\n";
            continue;
        }

        return comando;
    }
}

void Sistema::registrarUsuario(int tipo, const std::string &nome, const std::string &email)
{

    if (nome.empty()) {
        throw std::invalid_argument("O nome do usuario nao pode ser vazio.");
    }

    if (email.empty() || email.find('@') == std::string::npos) {
        throw std::invalid_argument("Email invalido. Insira um email contendo '@'.");
    }

    if (tipo < 1 || tipo > 3) {
        throw std::invalid_argument("Tipo de usuario invalido. Escolha 1, 2 ou 3.");
    }

    try{
        if (tipo == 1)
        {
            usuarios.push_back(std::make_shared<UsuarioComum>(nome, email));
        }
        else if (tipo == 2)
        {
            usuarios.push_back(std::make_shared<UsuarioAdm>(nome, email));
        }
        else if (tipo == 3)
        {
            usuarios.push_back(std::make_shared<UsuarioSeguranca>(nome, email));
        }
    }
    catch(const std::exception& e)
    {
        throw std::runtime_error(std::string("Falha ao criar usuario: ") + e.what());
    }

    if (usuarios.empty()) {
        throw std::runtime_error("Erro interno: nenhum usuario foi criado.");
    }



    idUsuarioAtivo = usuarios.back()->getId();
    timeline = Timeline(idUsuarioAtivo);

    try {
        gerenciador.salvarUsuarios(usuarios);
    } catch(const std::exception& e) {
        throw std::runtime_error("Erro ao salvar usuarios no arquivo.");
    }

}

void Sistema::criarPost()
{
    std::cin.ignore();
    std::string texto;
    std::cout << "Digite o texto do Tweet:" << std::endl;
    std::getline(std::cin, texto);

    if (texto.empty()) {
        std::cout << "Erro: o texto do post nao pode ser vazio.\n";
        return;
    }


    try{
        auto novoPost = std::make_shared<Post>(idProxPost++, idUsuarioAtivo, texto);

        timeline.addPost(novoPost);
        gerenciador.salvarPosts(timeline.getAllPosts());

        std::cout << "Post criado com sucesso! (ID: " << novoPost->getId() << " ) " << std::endl;
    }
        catch(const std::exception& e)
    {
        std::cout << "Erro ao criar o post: " << e.what() << std::endl;
        idProxPost--;
    }

    // gerenciador.salvarPost(novoPost);
}

void Sistema::visualizarTimeline()
{
    try {
    std::cout << "\n---------- TIMELINE ----------" << std::endl;

    const auto &posts = timeline.getAllPosts();

    if (posts.empty())
    {
        std::cout << "Ainda nao existem posts.\n";
        return;
    }

    for (const auto &p : posts)
    {
        if (!p) {
            std::cout << "Aviso: Post invalido encontrado e ignorado.\n";
            continue;
        }
        std::cout << "Id post: " << p->getId() << "\nId Autor: " << p->getAutorId() << std::endl;
        std::cout << p->getConteudo() << "\n"
                  << std::endl;
    }

    } catch(const std::exception& e) {
        std::cout << "Erro ao exibir a timeline: " << e.what() << "\n";
    }
}

void Sistema::alterarPerfil()
{

    std::shared_ptr<Usuario> usuarioAtivo = nullptr;
    for (auto &u : usuarios)
    {
        if (u->getId() == idUsuarioAtivo)
        {
            usuarioAtivo = u;
            break;
        }
    }

    if (!usuarioAtivo)
    {
        std::cout << "Erro: Usuário atual não encontrado.\n";
        return;
    }

    int opcao = 0;
    std::string alteracao;

    while (true)
    {

        std::cout << "\nAlterar Perfil:\n1) Nome\n2) Email\n3) Voltar\nOpcao: ";
        opcao = lerInteiroSeguro("Opcao: ");

        if (opcao == 1)
        {   
            
            std::cout << "Novo nome: ";
            std::cin >> alteracao;
            // usuario->setNome(alteracao);
            // criar sets para alteracoes
            // alterando direto no parametro
            usuarioAtivo->editarPerfil(alteracao, usuarioAtivo->getEmail());
            std::cout << "Nome alterado!\n";
            gerenciador.salvarUsuarios(usuarios);
        }
        else if (opcao == 2)
        {
            std::cout << "Novo email: ";
            std::cin >> alteracao;
            // usuario->setEmail(alteracao); 
            usuarioAtivo->editarPerfil(usuarioAtivo->getNome(), alteracao);
            std::cout << "Email alterado!\n";
            gerenciador.salvarUsuarios(usuarios);
        }
        else if (opcao == 3)
        {
            return;
        }
        else
        {
            std::cout << "Opcao invalida!\n";
        }
    }
}

void Sistema::addCurtida()
{
    int idPost = lerInteiroSeguro("Digite o ID do post para curtir: ");

    if (timeline.getAllPosts().empty()) {
        std::cout << "Nao existem posts para curtir.\n";
        return;
    }
    try {
        for (auto &p : timeline.getAllPosts())
        {   

            if (p->getId() == idPost)
            {
                p->adicionarCurtida(idUsuarioAtivo);
                std::cout << "Curtida add!" << std::endl;
                gerenciador.salvarPosts(timeline.getAllPosts());
                return;
            }
        }
        
    }

    catch (const std::exception& e) {
        std::cout << "Erro ao adicionar curtida: " << e.what() << "\n";
    }

    std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
    
}

void Sistema::addComentario()
{
    int idPost = lerInteiroSeguro("Digite o ID do post para comentar: ");

    std::shared_ptr<Post> post = timeline.getPost(idPost);

    if (post != nullptr)
    {
        std::cin.ignore();
        std::string texto;
        std::cout << "Digite seu comentario: ";
        std::getline(std::cin, texto);

        try
        {
            int idComentario = post->getContagemComentarios() + 1;

            Comentario novoComentario(idComentario, idUsuarioAtivo, texto);
            post->adicionarComentario(novoComentario);

            std::cout << "Comentario adicionado!\n";
            gerenciador.salvarPosts(timeline.getAllPosts());
        }
        catch (const std::exception &e)
        {
            std::cout << "Erro ao comentar: " << e.what() << std::endl;
        }
    }
    else
    {
        std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
    }
}

void Sistema::visualizarPost()
{
   int idPost = lerInteiroSeguro("Digite o ID do post para visualizar: ");

    
    if (timeline.getAllPosts().empty()) {
        std::cout << "Nao existem posts para visualizar.\n";
        return;
    }
    try{
        for (const auto &p : timeline.getAllPosts())
        {
            if (p && p->getId() == idPost)
            {
                std::cout << "\n POST " << std::endl;
                std::cout << "Autor: " << p->getAutorId() << std::endl;
                std::cout << "Texto: " << p->getConteudo() << std::endl;
                std::cout << "Curtidas: " << p->contarCurtidas() << "\n";
                // peagr todos os comentarios do post
                std::cout << "Comentarios (" << p->getContagemComentarios() << "):" << std::endl;
                if (p->getContagemComentarios() == 0)
                {
                    std::cout << "  Nenhum comentario neste post." << std::endl;
                }
                else
                {
                    for (const auto &c : p->getComentarios())
                    {
                        std::cout << "ID Comentario: " << c.getId()
                                << " / Autor ID: " << c.getAutorId()
                                << " / Texto: " << c.getTexto() << std::endl;
                    }
                }
                std::cout << "\n";
                return;
            }
        }
    }
    catch (const std::exception &e) {
        std::cout << "Erro ao visualizar o post: " << e.what() << "\n";
    }

    std::cout << "Post com ID " << idPost << " NAO existe." << std::endl;
}

void Sistema::visualizarUsuarios()
{
    std::cout << "\nDADOS DE TODOS OS USERS DA PLATAFORMA (Acesso restrito - ADM)\n"
              << std::endl;
    int quantUser = 0;
    for (const auto &u : usuarios)
    {
        std::cout << "ID: " << u->getId() << " - Nome: " << u->getNome() << " - Email: " << u->getEmail() << " - Numero de Seguidores: " << u->getNumSeguindo() << std::endl;
        quantUser++;
    }
    if (quantUser == 0)
        std::cout << "Sem usuarios cadastrados." << std::endl;
}

void Sistema::diagnosticoSeguranca()
{
    if (usuarios.empty())
    {
        std::cout << "Sem usuarios cadastrados." << std::endl;
        return;
    }
    std::cout << "\nDIAGNOSTICO DE SEGURANCA: POSTS CENSURADOS\n";

    int postsCensurados = 0;

    for (const auto &p : timeline.getAllPosts())
    {
        if (p->getConteudo().find('*') != std::string::npos)
        {
            std::cout << "Post ID: " << p->getId()
                      << " (Autor: " << p->getAutorId()
                      << ") contem linguagem inapropriada e será censurado." << std::endl;
            std::cout << "   Conteudo: " << p->getConteudo() << std::endl;
            postsCensurados++;
        }
    }
    if (postsCensurados == 0)
    {
        std::cout << "Nenhum post contendo palavras inapropriadas foi encontrado." << std::endl;
    }

    std::cout << "\n";
}

void Sistema::executar()
{

    iniciarSessao();

    bool ativo = true;

    while (ativo)
    {

        std::string comando = menuComandos();

        if (comando == "criar_post")
            criarPost();
        else if (comando == "visualizar_timeline")
            visualizarTimeline();
        else if (comando == "alterar_perfil")
            alterarPerfil();
        else if (comando == "add_curtida")
            addCurtida();
        else if (comando == "add_comentario")
            addComentario();
        else if (comando == "visualizar_post")
            visualizarPost();
        else if (comando == "visualizar_usuarios")
            visualizarUsuarios();
        else if (comando == "diagnostico_seguranca")
            diagnosticoSeguranca();
        else if (comando == "buscar_palavras_chave")
            buscarPalavrasChave();
        else if (comando == "fechar_programa")
        {
            std::cout << "Fechando o Twitter..." << std::endl;
            ativo = false;
        }
        else
        {
            std::cout << "Comando invalido." << std::endl;
        }
    }
}

std::shared_ptr<Usuario> Sistema::verificarUsuario(const std::string &nome)
{
    for (const auto &u_ptr : usuarios)
    {
        if (u_ptr->getNome() == nome)
        {
            return u_ptr;
        }
    }
    return nullptr;
}

void Sistema::iniciarSessao()
{
    std::cout << "\n--- BEM VINDO AO TWITTER PDS2 ---\n";
    std::cout << "Digite seu nome de usuario (username): @";
    std::string nome;
    std::cin >> nome;
    std::shared_ptr<Usuario> usuarioEncontrado = verificarUsuario(nome);
    if (usuarioEncontrado != nullptr)
    {
        std::cout << "Bem vindo de volta, @" << nome << "!\n";
        idUsuarioAtivo = usuarioEncontrado->getId();
        timeline = Timeline(idUsuarioAtivo);
        auto posts = gerenciador.carregarPosts();
        for (auto &p : posts)
        {
            timeline.addPost(p);
        }
    }
    else
    {
        std::cout << "Usuario @" << nome << " nao encontrado. Vamos criar sua conta.\n";
        std::cout << "Digite seu email: ";
        std::string email;
        std::cin >> email;

        int tipo = menuInicial();
        registrarUsuario(tipo, nome, email);
        std::cout << "Conta criada com sucesso!\n";
    }
}

void Sistema::buscarPalavrasChave()
{
    std::shared_ptr<Usuario> usuarioAtivo = nullptr;
    for (auto &u : usuarios)
    {
        if (u->getId() == idUsuarioAtivo)
        {
            usuarioAtivo = u;
            break;
        }
    }
    if (!usuarioAtivo || !usuarioAtivo->acessarSegurancaDigital())
    {
        std::cout << "Apenas usuarios de seguranca podem usar esta funcao.\n";
        return;
    }
    std::cout << "\n--- BUSCA POR PALAVRAS-CHAVE ---\n";
    std::cout << "Digite as palavras suspeitas  e para parar, digite 'fim':\n";

    std::vector<std::string> palavras;
    std::string palavra;

    while (std::cin >> palavra && palavra != "fim")
    {
        palavras.push_back(palavra);
    }

    if (palavras.empty())
    {
        std::cout << "Nenhuma palavra informada.\n";
        return;
    }

    std::cout << "Buscando posts...\n";
    auto postsEncontrados = gerenciador.buscarPostsPorPalavrasChave(palavras);

    if (postsEncontrados.empty())
    {
        std::cout << "Nenhum post encontrado com essas palavras.\n";
    }
    else
    {
        std::cout << "\nForam encontrados " << postsEncontrados.size() << " posts suspeitos:\n";
        for (const auto &p : postsEncontrados)
        {
            std::cout << "\n";
            std::cout << "Post ID: " << p->getId() << " | Autor ID: " << p->getAutorId() << "\n";
            std::cout << "Conteudo: " << p->getConteudo() << "\n";
        }
        std::cout << "\n";
    }
}

int Sistema::lerInteiroSeguro(const std::string& mensagem) {
    int valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor) {
            return valor;
        } else {
            std::cout << "Entrada invalida! Por favor, digite um numero inteiro.\n";
            std::cin.clear(); 
            std::cin.ignore(10000, '\n'); 
        }
    }
}