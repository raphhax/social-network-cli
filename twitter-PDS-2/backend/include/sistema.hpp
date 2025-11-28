#ifndef SISTEMA_HPP
#define SISTEMA_HPP

#include <vector>
#include <memory>
#include <string>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "usuarioComum.hpp"
#include "usuarioAdm.hpp"
#include "usuarioSeguranca.hpp"

class Sistema {
protected:
    std::vector<std::shared_ptr<Usuario>> usuarios;
    GerenciadorDados gerenciador;

    Timeline timeline; 
    int idUsuarioAtivo = 0;
    int idProxPost = 1;

    int menuInicial();
    std::string menuComandos();

    void registrarUsuario(int tipo, const std::string& nome, const std::string& email);
    void criarPost();
    void visualizarTimeline();
    void alterarPerfil();
    void addCurtida();
    void addComentario();
    void visualizarPost();
    void visualizarUsuarios();
    void diagnosticoSeguranca();
    void buscarPalavrasChave();
    void estatisticasSistema();
    int lerInteiroSeguro(const std::string& mensagem);
    void seguirUsuario();
    void deletarPost();
    void verPerfil();
    void esperarEnter();
    void limparTela();
    std::string getNomePeloId(int idUsuario);

    void iniciarSessao(); 
    std::shared_ptr<Usuario> verificarUsuario(const std::string& nome);

public:
    Sistema(GerenciadorDados gd);
    Sistema(); 

    ~Sistema();
    
    void executar();

    virtual void carregarDados();
    virtual void salvarDados();
};

#endif