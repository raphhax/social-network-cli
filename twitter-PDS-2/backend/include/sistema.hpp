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
private:
    //GerenciadorDados gerenciador;

    std::vector<std::shared_ptr<Usuario>> usuarios;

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

public:
    
    Sistema()
    {
        //usuarios = gerenciador.carregarUsuarios();
        //gerenciador.carregarTimeline(timeline);
    }

    ~Sistema() {
        //gerenciador.salvarUsuarios(usuarios);
        //gerenciador.salvarTimeline(timeline);
    }
    
    void executar();
};

#endif
