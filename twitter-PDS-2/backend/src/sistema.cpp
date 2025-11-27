#include "sistema.hpp"
#include <iostream>
#include <iomanip>
#include <map>
#include <algorithm>
#include <vector>
#define RESET "\033[0m"
#define RED "\033[31m"     // Erros
#define GREEN "\033[32m"   // Sucesso
#define YELLOW "\033[33m"  // Alertas
#define BLUE "\033[34m"    // Informações
#define MAGENTA "\033[35m" // Títulos
#define CYAN "\033[36m"    // Nomes de usuário
#define BOLD "\033[1m"     // Negrito

Sistema::Sistema(GerenciadorDados gd) : gerenciador(std::move(gd))
{
    this->carregarDados();
}

Sistema::Sistema() : gerenciador("usuarios.json", "posts.json", "comentarios.json")
{
    this->carregarDados();
}

Sistema::~Sistema()
{
    this->salvarDados();
}

void Sistema::carregarDados()
{
    usuarios = gerenciador.carregarUsuarios();

    for (const auto &u_ptr : usuarios)
    {
        Usuario::atualizarProximoId(u_ptr->getId());
    }

    auto posts = gerenciador.carregarPosts();
    for (auto &p : posts)
    {
        timeline.addPost(p);

        if (p->getId() >= idProxPost)
        {
            idProxPost = p->getId() + 1;
        }
    }
}

void Sistema::salvarDados()
{
    gerenciador.salvarUsuarios(usuarios);
    gerenciador.salvarPosts(timeline.getAllPosts());
}

int Sistema::menuInicial()
{
    int opcaoAcesso;
    limparTela();
    std::cout << CYAN << R"(
  _______       _ _   _                  
 |__   __|     (_) | | |                 
    | |_      ___| |_| |_ ___ _ __       
    | \ \ /\ / / | __| __/ _ \ '__|      
    | |\ V  V /| | |_| ||  __/ |         
    |_| \_/\_/ |_|\__|\__\___|_|         
          PDS-2 EDITION
)" << RESET << std::endl;
    do
    {
        std::cout << BLUE << "Selecione o seu tipo de acesso:\n"
                  << RESET;
        std::cout << CYAN << "1 - Usuario Comum\n"
                  << RESET;
        std::cout << CYAN << "2 - Usuario Administrador\n"
                  << RESET;
        std::cout << CYAN << "3 - Usuario de Seguranca\n"
                  << RESET;
        opcaoAcesso = lerInteiroSeguro("Opcao: ");
    } while (opcaoAcesso < 1 || opcaoAcesso > 3);
    return opcaoAcesso;
}

std::string Sistema::menuComandos()
{
    limparTela();
    std::string comando;
    std::cout << BOLD << "\nComandos disponiveis:\n"
              << RESET;
    std::cout << BLUE << "- criar_post\n- visualizar_timeline\n- alterar_perfil\n"
              << RESET;
    std::cout << BLUE << "- visualizar_post\n"
              << RESET;
    std::cout << BLUE << "- visualizar_usuarios\n- diagnostico_seguranca\n"
              << RESET;
    std::cout << BLUE << "- estatisticas\n"
              << RESET;
    std::cout << BLUE << "- seguir_usuario\n- deletar_post\n"
              << RESET;
    std::cout << BLUE << "- meu_perfil\n"
              << RESET;
    std::cout << RED << "- fechar_programa\n\n"
              << RESET;
    std::cout << BOLD << "Digite o comando: " << RESET;
    std::cin >> comando;
    return comando;
}

void Sistema::registrarUsuario(int tipo, const std::string &nome, const std::string &email)
{
    if (tipo == 1)
        usuarios.push_back(std::make_shared<UsuarioComum>(nome, email));
    else if (tipo == 2)
        usuarios.push_back(std::make_shared<UsuarioAdm>(nome, email));
    else if (tipo == 3)
        usuarios.push_back(std::make_shared<UsuarioSeguranca>(nome, email));

    idUsuarioAtivo = usuarios.back()->getId();
    timeline = Timeline(idUsuarioAtivo);
    auto posts = gerenciador.carregarPosts();
    for (auto &p : posts)
    {
        timeline.addPost(p);
    }
    salvarDados();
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
    limparTela();
    std::cout << CYAN << R"(
  _______       _ _   _                  
 |__   __|     (_) | | |                 
    | |_      ___| |_| |_ ___ _ __       
    | \ \ /\ / / | __| __/ _ \ '__|      
    | |\ V  V /| | |_| ||  __/ |         
    |_| \_/\_/ |_|\__|\__\___|_|         
          PDS-2 EDITION
)" << RESET << std::endl;
     std::cout << BOLD << "Digite seu nome de usuario (username): @" << RESET;

    std::string nome;
    if (!(std::cin >> nome)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << RED << "Entrada invalida para nome de usuario.\n" << RESET;
        return;
    }

    if (nome.empty()) {
        std::cout << RED << "Nome nao pode ser vazio.\n" << RESET;
        return;
    }

    std::shared_ptr<Usuario> usuarioEncontrado = verificarUsuario(nome);

    if (usuarioEncontrado != nullptr) {
        std::cout << GREEN << "Bem vindo de volta, " << RESET << CYAN << "@" << nome << RESET << "!\n";

        idUsuarioAtivo = usuarioEncontrado->getId();
        timeline = Timeline(idUsuarioAtivo);

        auto posts = gerenciador.carregarPosts();
        for (auto &p : posts) {
            if (p != nullptr) {
                timeline.addPost(p);
            }
        }
    } else {
        std::cout << RED << "Usuario @" << nome << " nao encontrado. Vamos criar sua conta.\n" << RESET;

        std::cout << BOLD << "Digite seu email: " << RESET;
        std::string email;

        if (!(std::cin >> email)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << RED << "Email invalido.\n" << RESET;
            return;
        }

        if (email.empty() || email.find('@') == std::string::npos) {
            std::cout << RED << "Formato de email invalido.\n" << RESET;
            return;
        }

        int tipo = menuInicial();
        registrarUsuario(tipo, nome, email);

        std::cout << GREEN << "Conta criada com sucesso!\n" << RESET;
    }
}

void Sistema::executar()
{
    iniciarSessao();

    bool ativo = true;
    while (ativo)
    {
        std::string comando = menuComandos();

        if (comando.empty())
        {
            std::cout << RED << "Entrada vazia. Digite um comando valido.\n" << RESET;
        }

        if (comando == "criar_post")
            criarPost();
        else if (comando == "visualizar_timeline")
            visualizarTimeline();
        else if (comando == "alterar_perfil")
            alterarPerfil();
        else if (comando == "visualizar_post")
            visualizarPost();
        else if (comando == "visualizar_usuarios")
            visualizarUsuarios();
        else if (comando == "diagnostico_seguranca")
            diagnosticoSeguranca();
        else if (comando == "estatisticas")
            estatisticasSistema();
        else if (comando == "seguir_usuario")
            seguirUsuario();
        else if (comando == "deletar_post")
            deletarPost();
        else if (comando == "meu_perfil")
            verPerfil();
        else if (comando == "fechar_programa")
        {
            std::cout << RED << "Fechando o Twitter..." << RESET << std::endl;
            ativo = false;
        }
        else
        {
            std::cout << RED << "Comando invalido." << RESET << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        if (ativo)
        {
            esperarEnter();
        }
    }
}

int Sistema::lerInteiroSeguro(const std::string &mensagem) {
    int valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor) {
            std::cin.ignore();
            return valor;
        } else {
            if (std::cin.eof()) {
                std::cout << RED
                          << "Erro: fluxo de entrada encerrado (EOF). Encerrando operacao.\n"
                          << RESET;
                return 0;
            }
            std::cout << "Entrada invalida. Por favor, digite um numero inteiro.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
    }
}


void Sistema::buscarPalavrasChave()
{
    std::cout << "Digite a palavra-chave para buscar nos posts: ";
    std::string termo;
    std::cin >> termo;

    std::cout << "\n--- RESULTADOS DA BUSCA ---\n";
    bool encontrou = false;
    for (const auto &p : timeline.getAllPosts())
    {
        if (p->getConteudo().find(termo) != std::string::npos)
        {
            std::cout << "Post ID " << p->getId() << " (@" << p->getAutorId() << "): " << p->getConteudo() << "\n";
            encontrou = true;
        }
    }

    if (!encontrou)
    {
        std::cout << "Nenhum post encontrado com a palavra '" << termo << "'.\n";
    }
    std::cout << "---------------------------\n";
}

void Sistema::criarPost()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string texto;
    std::cout << BOLD << "Digite o texto do Tweet:" << RESET << std::endl;

    if (!std::getline(std::cin, texto))
    {
        if (std::cin.eof())
        {
            std::cout << RED << "Erro: Entrada encerrada inesperadamente (EOF).\n" << RESET;
            return;
        }
        std::cin.clear();
        std::cout << RED << "Erro ao ler o texto do post.\n" << RESET;
        return;
    }

    if (texto.empty())
    {
        std::cout << RED << "O post nao pode ser vazio.\n" << RESET;
        return;
    }

    auto novoPost = std::make_shared<Post>(idProxPost++, idUsuarioAtivo, texto);

    timeline.addPost(novoPost);

    try{
        gerenciador.salvarPosts(timeline.getAllPosts());
    }
    catch (const std::exception &e)
    {
        std::cout << RED << "Erro ao salvar post: " << e.what() << RESET << std::endl;
        return;
    }
    

    std::cout << GREEN << "Post criado com sucesso! (ID: " << novoPost->getId() << " ) " << RESET << std::endl;
}

void Sistema::visualizarTimeline()
{
    limparTela();
    std::cout << "\n"
              << BOLD << MAGENTA << "=== TIMELINE DO TWITTER ===" << RESET << "\n\n";

    const auto &posts = timeline.getAllPosts();

    if (posts.empty())
    {
        std::cout << YELLOW << "  (Nenhum post encontrado. Seja o primeiro a postar!)" << RESET << "\n";
        return;
    }

    for (auto it = posts.rbegin(); it != posts.rend(); ++it)
    {
        const auto &p = *it;

        std::cout << BLUE << "-----------------------------------------------" << RESET << "\n";

        std::cout << BLUE << "|" << CYAN << BOLD << "@" << getNomePeloId(p->getAutorId()) << RESET
                  << " (ID: " << p->getId() << ")"
                  << "\t" << YELLOW << "[" << p->getData() << "]" << RESET << "\n";

        std::cout << BLUE << "-----------------------------------------------" << RESET << "\n";

        std::cout << "| " << p->getConteudo() << "\n";

        std::cout << GREEN << p->contarCurtidas() << RESET
                  << " curtidas   "
                  << MAGENTA << p->getContagemComentarios() << RESET
                  << " comentarios" << "\n\n";
    }
    std::cout << BOLD << "==============================================" << RESET << "\n";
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
        std::cout << RED << "Erro: Usuário atual não encontrado.\n"
                  << RESET;
        return;
    }

    while (true)
    {
        std::cout << BOLD << "\nAlterar Perfil:\n"
                  << RESET << BLUE << "1) Nome\n2) Email\n3) Voltar\n"
                  << RESET;
        int opcao = lerInteiroSeguro("Opcao: ");

        if (opcao == 1)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string novoNome;
            std::cout << BOLD << "Novo nome: " << RESET;
            
            if (!std::getline(std::cin, novoNome))
            {
                std::cin.clear();
                std::cout << RED << "Erro ao ler nome.\n" << RESET;
                continue;
            }

            if (novoNome.empty())
            {
                std::cout << RED << "Nome nao pode ser vazio.\n" << RESET;
                continue;
            }


            usuarioAtivo->editarPerfil(novoNome, usuarioAtivo->getEmail());

            try{
                 gerenciador.salvarUsuarios(usuarios);
            }
            catch (const std::exception &e)
            {
                std::cout << RED << "Erro ao salvar: " << e.what() << RESET << "\n";
            }
            std::cout << GREEN << "Nome alterado!\n"
                      << RESET;
            
        }
        else if (opcao == 2)
        {   
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << BOLD << "Novo email: " << RESET;
            std::string novoEmail;

            if (!std::getline(std::cin, novoEmail))
            {
                std::cin.clear();
                std::cout << RED << "Erro ao ler email.\n" << RESET;
                continue;
            }

            if (novoEmail.empty() || novoEmail.find('@') == std::string::npos)
            {
                std::cout << RED << "Email invalido.\n" << RESET;
                continue;
            }

            usuarioAtivo->editarPerfil(usuarioAtivo->getNome(), novoEmail);

                        try
            {
                gerenciador.salvarUsuarios(usuarios);
            }
            catch (const std::exception &e)
            {
                std::cout << RED << "Erro ao salvar: " << e.what() << RESET << "\n";
            }

            std::cout << GREEN << "Email alterado!\n"
                      << RESET;
            
        }
        else if (opcao == 3)
        {
            return;
        }
        else
        {
            std::cout << RED << "Opcao invalida!\n"
                      << RESET;
        }
    }
}

void Sistema::addCurtida()
{
    int idPost = lerInteiroSeguro("Digite o ID do post para curtir: ");

    for (auto &p : timeline.getAllPosts())
    {
        if (p->getId() == idPost)
        {
            try
            {
                p->adicionarCurtida(idUsuarioAtivo);
                std::cout << GREEN << "Curtida adicionada!" << RESET << std::endl;
                gerenciador.salvarPosts(timeline.getAllPosts());
            }
            catch (const std::exception &e)
            {
                std::cout << RED << "Erro: " << RESET << e.what() << std::endl;
            }
            return;
        }
    }
    std::cout << RED << "Post com ID " << idPost << " NAO existe." << RESET << std::endl;
}

void Sistema::addComentario()
{
    int idPost = lerInteiroSeguro("Digite o ID do post para comentar: ");

    std::shared_ptr<Post> post = timeline.getPost(idPost);

    if (post == nullptr){
        std::cout << RED << "Post com ID " << idPost << " NAO existe." << RESET << std::endl;
        return;
    }
    
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::string texto;
        std::cout << BOLD << "Digite seu comentario: " << RESET;
        
        if (!std::getline(std::cin, texto)) {
            if (std::cin.eof()) {
                std::cout << RED << "Erro: entrada encerrada inesperadamente (EOF).\n" << RESET;
                return;
            }
            std::cin.clear();
            std::cout << RED << "Erro ao ler o comentario.\n" << RESET;
            return;
        }

        if (texto.empty())
        {
            std::cout << RED << "O comentario nao pode ser vazio.\n" << RESET;
            return;
        }

        try
        {
            int idComentario = post->getContagemComentarios() + 1;

            Comentario novoComentario(idComentario, idUsuarioAtivo, texto);
            post->adicionarComentario(novoComentario);

            std::cout << GREEN << "Comentario adicionado!\n"
                      << RESET;     
            gerenciador.salvarPosts(timeline.getAllPosts());
        }
        catch (const std::exception &e)
        {
            std::cout << RED << "Erro ao comentar: " << RESET << e.what() << std::endl;
        }
    

}

void Sistema::visualizarPost()
{
    int idPost = lerInteiroSeguro("Digite o ID do post para abrir: ");

    if (idPost < 0)
    {       
        std::cout << RED << "ID de post invalido.\n" << RESET;
        return;
    }

    std::shared_ptr<Post> post = timeline.getPost(idPost);

    if (post == nullptr)
    {
        std::cout << RED << "Post com ID " << idPost << " NAO existe." << RESET << std::endl;
        return;
    }

    bool visualizando = true;
    while (visualizando)
    {
        limparTela();
        std::cout << "\n"
                  << MAGENTA << "=== DETALHES DO POST ===" << RESET << "\n";
        std::cout << CYAN << "@" << getNomePeloId(post->getAutorId()) << RESET << "\n";
        std::cout << "\"" << post->getConteudo() << "\"\n";
        std::cout << YELLOW << "[" << post->getData() << "]" << RESET << "\n";
        std::cout << "------------------------\n";
        std::cout << GREEN << post->contarCurtidas() << " curtidas" << RESET << " | "
                  << MAGENTA << post->getContagemComentarios() << " comentarios" << RESET << "\n";

        if (post->getContagemComentarios() > 0)
        {
            std::cout << "\nComentarios:\n";
            for (const auto &c : post->getComentarios())
            {
                std::cout << " > " << CYAN << "@" << getNomePeloId(c.getAutorId()) << RESET
                          << ": " << c.getTexto() << "\n";
            }
        }
        std::cout << "------------------------\n";

        std::cout << "1) Curtir este post\n";
        std::cout << "2) Comentar neste post\n";
        std::cout << "3) Voltar para o menu principal\n";

        int opcao = lerInteiroSeguro("Escolha: ");

        if (opcao == 1)
        {
            try
            {
                post->adicionarCurtida(idUsuarioAtivo);
                std::cout << GREEN << "\nVoce curtiu este post!\n"
                          << RESET;
                gerenciador.salvarPosts(timeline.getAllPosts());
                esperarEnter();
            }
            catch (const std::exception &e)
            {
                std::cout << RED << "\nErro: " << e.what() << RESET << "\n";
                esperarEnter();
            }
        }
        else if (opcao == 2)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string texto;  
            std::cout << "\nDigite seu comentario: ";

            if (!std::getline(std::cin, texto))
            {
                if (std::cin.eof())
                {
                    std::cout << RED << "Erro: entrada encerrada inesperadamente (EOF).\n" << RESET;
                    return;
                }

                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
                std::cout << RED << "Erro ao ler comentario.\n" << RESET;
                esperarEnter();
                continue;
            }

            if (texto.empty())
            {
                std::cout << RED << "O comentario nao pode ser vazio.\n" << RESET;
                esperarEnter();
                continue;
            }

            try
            {
                int idComentario = post->getContagemComentarios() + 1;
                Comentario novoComentario(idComentario, idUsuarioAtivo, texto);
                post->adicionarComentario(novoComentario);
                std::cout << GREEN << "Comentario enviado!\n"
                          << RESET;
                gerenciador.salvarPosts(timeline.getAllPosts());
                esperarEnter();
            }
            catch (const std::exception &e)
            {
                std::cout << RED << "Erro: " << e.what() << RESET << "\n";
                esperarEnter();
            }
        }
        else if (opcao == 3)
        {
            visualizando = false;
        }
        else
        {
            std::cout << "Opcao invalida.\n";
            esperarEnter();
        }
    }
}

void Sistema::visualizarUsuarios() {
    std::cout << MAGENTA 
              << "\n======== LISTA DE USUARIOS ========\n"
              << RESET;

    if (usuarios.empty()) {
        std::cout << RED << "Sem usuarios cadastrados.\n" << RESET;
        return;
    }

    try {
        int quantUser = 0;
        for (const auto &u : usuarios) {
            if (!u) {
                std::cout << RED << "(Usuario invalido encontrado.)\n"
                          << RESET;
                continue;
            }

            std::cout << "ID: " << u->getId()
                      << " - Nome: " << CYAN << "@" << u->getNome() << RESET
                      << " - Email: " << u->getEmail()
                      << " - Seguindo: " << u->getNumSeguindo()
                      << std::endl;
            quantUser++;
        }
        if (quantUser == 0) {
            std::cout << RED << "Nenhum usuario valido encontrado.\n" << RESET;
        }
    }
    catch (const std::exception &e) {
        std::cout << RED << "Erro ao exibir usuarios: " << e.what()
                  << RESET << "\n";
    }
}


void Sistema::diagnosticoSeguranca()
{
    if (usuarios.empty())
    {
        std::cout << "Sem usuarios cadastrados." << std::endl;
        return;
    }
    std::cout << MAGENTA << "\n======== DIAGNOSTICO DE SEGURANCA ========\n"
              << RESET;

    int postsCensurados = 0;

    for (const auto &p : timeline.getAllPosts())
    {
        if (p->getConteudo().find('*') != std::string::npos)
        {
            std::cout << "Post ID: " << p->getId()
                      << " (Autor: " << p->getAutorId()
                      << ") contem linguagem inapropriada." << std::endl;
            std::cout << "   Conteudo: " << p->getConteudo() << std::endl;
            postsCensurados++;
        }
    }
    if (postsCensurados == 0)
    {
        std::cout << RED << "Nenhum post censurado encontrado." << RESET << std::endl;
    }
    std::cout << "\n";
}

void Sistema::seguirUsuario()
{
    std::cout << "\n--- SEGUIR USUARIO ---\n";
    std::cout << BOLD << "Digite o @username de quem voce quer seguir: " << RESET;

    std::string nomeAlvo;

    
    if (!(std::cin >> nomeAlvo))
    {
        if (std::cin.eof())
        {
            std::cout << RED << "Erro: Entrada encerrada inesperadamente (EOF).\n" << RESET;
            return;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "Entrada invalida para nome de usuario.\n" << RESET;
        return;
    }

    if (nomeAlvo.empty())
    {
        std::cout << RED << "O username nao pode ser vazio.\n" << RESET;
        return;
    }

    
    std::shared_ptr<Usuario> eu = nullptr;
    for (auto &u : usuarios)
    {
        if (u->getId() == idUsuarioAtivo)
        {
            eu = u;
            break;
        }
    }

    if (!eu)
    {
        std::cout << RED << "Erro: Sessao invalida. Usuario atual nao encontrado.\n" << RESET;
        return;
    }

    
    std::shared_ptr<Usuario> alvo = verificarUsuario(nomeAlvo);

    if (!alvo)
    {
        std::cout << RED << "Usuario @" << nomeAlvo << " nao encontrado.\n" << RESET;
        return;
    }

   
    if (eu->getId() == alvo->getId())
    {
        std::cout << RED << "Voce nao pode seguir a si mesmo.\n" << RESET;
        return;
    }

    
    const auto &seguindo = eu->getSeguindo();
    bool jaSegue = false;

    for (int id : seguindo)
    {
        if (id == alvo->getId())
        {
            jaSegue = true;
            break;
        }
    }

    if (jaSegue)
    {
        std::cout << RED << "Voce ja segue @" << nomeAlvo << ".\n" << RESET;
        return;
    }

    
    try
    {
        eu->seguirUsuario(alvo->getId());
        alvo->adicionarSeguidor(eu->getId());

        gerenciador.salvarUsuarios(usuarios);

        std::cout << GREEN << "Sucesso! Agora voce esta seguindo "
                  << RESET << CYAN << "@" << nomeAlvo << RESET << ".\n";
    }
    catch (const std::exception &e)
    {
        std::cout << RED << "Erro ao atualizar dados de usuarios: " << e.what() << RESET << "\n";
    }
}


void Sistema::verPerfil()
{
    std::shared_ptr<Usuario> eu = nullptr;
    for (auto &u : usuarios)
    {
        if (u->getId() == idUsuarioAtivo)
        {
            eu = u;
            break;
        }
    }
    if (eu == nullptr)
        return;

    std::cout << MAGENTA << "\n================ MEU PERFIL ================\n"
              << RESET;
    std::cout << "Nome: " << CYAN << "@" << eu->getNome() << "\n"
              << RESET;
    std::cout << "Email: " << eu->getEmail() << "\n";
    std::cout << "Meu ID: " << eu->getId() << "\n";
    std::cout << "--------------------------------------------\n";

    std::cout << "Seguidores: " << eu->getSeguidores().size() << "\n";
    std::cout << "Seguindo:   " << eu->getSeguindo().size() << "\n";

    std::cout << "\n--- PESSOAS QUE EU SIGO ---\n";
    if (eu->getSeguindo().empty())
    {
        std::cout << RED << "(Voce nao segue ninguem)\n"
                  << RESET;
    }
    else
    {
        for (int idSeguido : eu->getSeguindo())
        {
            bool encontrado = false;
            for (const auto &u : usuarios)
            {
                if (u->getId() == idSeguido)
                {
                    std::cout << "> " << CYAN << "@" << u->getNome() << "\n"
                              << RESET;
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado)
            {
                std::cout << RED << "> (Usuario deletado ou desconhecido - ID: " << idSeguido << ")\n"
                          << RESET;
            }
        }
    }
    std::cout << "============================================\n";
}

void Sistema::esperarEnter()
{
    std::cout << BOLD << "\nPressione ENTER para continuar..." << RESET; 
    std::cin.ignore(10000, '\n'); 
    std::string dummy;
    std::getline(std::cin, dummy);
}

void Sistema::limparTela()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

std::string Sistema::getNomePeloId(int idUsuario)
{
    for (const auto &u : usuarios)
    {
        if (u->getId() == idUsuario)
        {
            return u->getNome();
        }
    }
    return "Desconhecido";
}

void Sistema::deletarPost()
{
    std::cout << "\n--- DELETAR POST ---\n";
    int idPost = lerInteiroSeguro("Digite o ID do post que deseja deletar: ");

    if (!(std::cin >> idPost))
    {
        std::cout << RED << "Entrada invalida.\n"
                  << RESET;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }
    std::cin.ignore();

    std::shared_ptr<Post> post = timeline.getPost(idPost);

    if (post == nullptr)
    {
        std::cout << RED << "Post nao encontrado.\n"
                  << RESET;
        return;
    }

    std::shared_ptr<Usuario> eu = nullptr;
    for (auto &u : usuarios)
    {
        if (u->getId() == idUsuarioAtivo)
        {
            eu = u;
            break;
        }
    }

    if (!eu)
        return;

    bool ehDono = (post->getAutorId() == idUsuarioAtivo);

    std::string nivel = eu->nivelAcesso();
    bool ehAdmin = (nivel == "Admin" || nivel == "Administrador");

    if (ehDono || ehAdmin)
    {
        if (timeline.removePost(idPost))
        {
            std::cout << GREEN << "Post deletado com sucesso!\n"
                      << RESET;

            gerenciador.salvarPosts(timeline.getAllPosts());
        }
        else
        {
            std::cout << RED << "Erro interno ao remover post.\n"
                      << RESET;
        }
    }
    else
    {
        std::cout << RED << "ERRO: Voce nao tem permissao para deletar este post.\n"
                  << RESET;
    }
}

std::string desenharBarra(int valor, int maxValor, int larguraMax = 20) {
    if (maxValor == 0) return "";
    int tamanho = (valor * larguraMax) / maxValor;
    std::string barra = "";
    for (int i = 0; i < tamanho; ++i) barra += "|"; 
    return barra;
}

void Sistema::estatisticasSistema()
{
    limparTela();
    std::cout << BOLD << MAGENTA << "\n========= ESTATISTICAS =========" << RESET << "\n\n";
    
    int totalUsuarios = usuarios.size();
    int totalPosts = 0;
    int totalCurtidas = 0;
    int totalComentarios = 0;

    std::shared_ptr<Post> postMaisCurtido = nullptr;
    std::shared_ptr<Post> postMaisComentado = nullptr;
    int maxCurtidas = -1;
    int maxComentarios = -1;

    std::map<int, int> postsPorUsuario; 

    for (const auto &p : timeline.getAllPosts())
    {
        totalPosts++;
        int likes = p->contarCurtidas();
        int coments = p->getContagemComentarios();

        totalCurtidas += likes;
        totalComentarios += coments;

        if (likes > maxCurtidas) {
            maxCurtidas = likes;
            postMaisCurtido = p;
        }

        if (coments > maxComentarios) {
            maxComentarios = coments;
            postMaisComentado = p;
        }

        postsPorUsuario[p->getAutorId()]++;
    }

    std::shared_ptr<Usuario> topInfluencer = nullptr; 
    std::shared_ptr<Usuario> topAtivo = nullptr;      
    size_t maxSeguidores = 0;
    int maxPostsUser = -1;

    for (const auto& u : usuarios) {
        if (u->getSeguidores().size() >= maxSeguidores) {
            maxSeguidores = u->getSeguidores().size();
            topInfluencer = u;
        }
        
        int postsDesteUser = postsPorUsuario[u->getId()];
        if (postsDesteUser > maxPostsUser) {
            maxPostsUser = postsDesteUser;
            topAtivo = u;
        }
    }

    double mediaLikes = (totalPosts > 0) ? (double)totalCurtidas / totalPosts : 0.0;

    std::cout << BLUE << "-- METRICAS GERAIS -----------------------------" << RESET << "\n";
    std::cout << "| Usuarios:    " << BOLD << std::setw(5) << totalUsuarios << RESET 
              << " | Posts Totais: " << BOLD << std::setw(5) << totalPosts << RESET << " |\n";
    std::cout << "| Interacoes:  " << GREEN << std::setw(5) << (totalCurtidas + totalComentarios) << RESET 
              << " | Media Curtidas:  " << YELLOW << std::setw(5) << std::fixed << std::setprecision(1) << mediaLikes << RESET << " |\n";
    std::cout << BLUE << "------------------------------------------" << RESET << "\n\n";

    std::cout << BLUE << "--- DESTAQUES DA COMUNIDADE --------------------" << RESET << "\n";
    
    if (topInfluencer) {
        std::cout << "| " << CYAN << "Mais Seguido: " << RESET << "@" << std::setw(15) << std::left << topInfluencer->getNome() 
                  << GREEN << std::right << std::setw(4) << maxSeguidores << " Seguidores" << RESET << " |\n";
    } else {
        std::cout << "| " << CYAN << "Mais Seguido: " << RESET << std::setw(20) << " (N/A) " << "      |\n";
    }

    if (topAtivo && maxPostsUser > 0) {
        std::cout << "| " << CYAN << "Mais Ativo: " << RESET << "@" << std::setw(15) << std::left << topAtivo->getNome() 
                  << YELLOW << std::right << std::setw(4) << maxPostsUser << " Posts" << RESET << " |\n";
    } else {
        std::cout << "| " << CYAN << "Mais Ativo: " << RESET << std::setw(20) << " (N/A) " << "      |\n";
    }
    std::cout << BLUE << "-----------------------------------------------" << RESET << "\n\n";

    if (postMaisCurtido && maxCurtidas > 0) {
        std::cout << YELLOW << " POST DESTAQUE:" << RESET << "\n";
        std::cout << "  @" << getNomePeloId(postMaisCurtido->getAutorId()) << ": \"" 
                  << postMaisCurtido->getConteudo() << "\" " << GREEN << maxCurtidas << " Curtidas" << RESET << "\n";
    }

    if (postMaisComentado && maxComentarios > 0 && postMaisComentado != postMaisCurtido) {
        std::cout << YELLOW << " POST MAIS DEBATIDO:" << RESET << "\n";
        std::cout << "  @" << getNomePeloId(postMaisComentado->getAutorId()) << ": \"" 
                  << postMaisComentado->getConteudo() << "\" " << GREEN << maxComentarios << " Comentarios" << RESET << "\n\n";
    }

    std::vector<std::pair<int, int>> rankingAtividade;
    for (auto const& [id, qtd] : postsPorUsuario) {
        rankingAtividade.push_back({id, qtd});
    }

    // Ordena do maior para o menor (Lambda function)
    std::sort(rankingAtividade.begin(), rankingAtividade.end(), 
              [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
                  return a.second > b.second; 
              });

    std::cout << BLUE << "---GRAFICO: USUARIOS MAIS ATIVOS (POSTS) -------------" << RESET << "\n";
    
    int maxExibidos = (rankingAtividade.size() < 5) ? rankingAtividade.size() : 5;
    int maiorQtdNoGrafico = (maxExibidos > 0) ? rankingAtividade[0].second : 1;

    if (maxExibidos == 0) {
        std::cout << "| " << YELLOW << "Sem dados para exibir." << std::setw(36) << " " << RESET << "|\n";
    } else {
        for (int i = 0; i < maxExibidos; ++i) {
            int id = rankingAtividade[i].first;
            int qtd = rankingAtividade[i].second;
            std::string nome = getNomePeloId(id);

            std::string label = "@" + nome;
            const int TAM_COLUNA_NOME = 15;
            if (label.size() > TAM_COLUNA_NOME) {
                label = label.substr(0, TAM_COLUNA_NOME - 2) + "..";
            }
            std::string barra = desenharBarra(qtd, maiorQtdNoGrafico, 20); 
            std::cout << "| " << std::setw(TAM_COLUNA_NOME) << std::left << label 
                      << " | " << CYAN << std::left << std::setw(20) << barra << RESET 
                      << " " << std::setw(3) << qtd << " |\n";
    }
}
    std::cout << BLUE << "------------------------------------------------------" << RESET << "\n";
}
