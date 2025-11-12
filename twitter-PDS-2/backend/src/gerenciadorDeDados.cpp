#include "gerenciadorDeDados.hpp"
#include <iostream>
#include <fstream>

using namespace std;

GerenciadorDados::GerenciadorDados(const string& usuarios,const string& posts)
: caminhoUsuarios(usuarios), caminhoPosts(posts) {}


GerenciadorDados::GerenciadorDados(const string& usuarios,const string& posts,const string& comentarios)
: caminhoUsuarios(usuarios), caminhoPosts(posts), caminhoComentarios(comentarios) {}


string GerenciadorDados::escape(const string& s) {

    string saida;


    for (char c : s) {
        switch (c) {
            case ';':
                saida += "\\;"; 
                break; 
            case ':':
                saida += "\\:";
                break;
            case '\n':
                saida += "\\n";
                break; 
            case '\\':
                saida += "\\\\";
                break; 
            default:
                saida += c;
                break;
        }
    }
    return saida;
}


    string GerenciadorDados::unescape(const string& s) {
        string saida;
        for (int i = 0; i < s.size(); i++) {
           
            if (s[i] == '\\' && i + 1 < s.size()) {
        
                char n = s[i + 1];
                    switch (n) {
                        case 'n':
                            saida +='\n';
                            i++;
                            break;
                        case ';':
                            saida += ';';
                            i++;
                            break;
                        case ':':
                            saida += ':';
                            i++;
                            break;
                        case '\\':
                            saida += '\\';
                            i++; break;
                        default: saida += s[i]; break;
                }
            } else {
                saida += s[i];
            }
        }
        return saida;
}




void GerenciadorDados::salvarUsuarios(const vector<Usuario>& usuarios) {
    ofstream out(caminhoUsuarios);
    if (!out){
        throw runtime_error("Nao foi possivel abrir arquivo de usuarios para escrita");
    }
    

    for (const Usuario& u : usuarios){
        out << "nome:" << escape(u.getNome()) << "\n";
    }
}

vector<Usuario> GerenciadorDados::carregarUsuarios() {
    ifstream in(caminhoUsuarios);
    vector<Usuario> usuarios;
    if (!in) return usuarios; 
    string linha;
    int proxId = 1; 
    while (getline(in, linha)) { 
        if (linha.rfind("nome:", 0) == 0) { 
            string nome = unescape(linha.substr(5));
            //usuarios.emplace_back(proxId++, nome, string{}, string{});
            usuarios.emplace_back(proxId++, nome, string{});
            
        }
    }

    return usuarios;
}


void GerenciadorDados::salvarPosts(const vector<Post>& posts) {
    ofstream out(caminhoPosts);
    if (!out){
        throw runtime_error("Nao foi possivel abrir arquivo de posts para escrita");
    }

    for (const Post& p : posts) {
        
        const string donoStr = to_string(p.getAutorId());
        const int qtComentarios = p.getContagemComentarios();
        const int qtCurtidas = p.contarCurtidas();


        out << "id:" << p.getId()
        << ";tweet:" << escape(p.getConteudo())
        << ";dono:" << escape(donoStr)
        << ";qt_comentario:" << qtComentarios
        << ";qt_curtida:" << qtCurtidas
        << "\n";
    }
}

vector<string> split_unescaped(const string& s, char sep) {
    vector<string> partes; 
    string atual; 
    bool esc = false;  

    for (int i = 0; i < s.size(); i++) {
        char c = s[i];
        if (esc) { 
            
            atual.push_back(c);
            esc = false;
            continue; 
        }
        if (c == '\\') {
            esc = true; 
            atual.push_back('\\'); 
            continue; 
        }
        if (c == sep) { 
            partes.push_back(atual);
            atual.clear();
        } else {
            atual.push_back(c);
        }
    }
    partes.push_back(atual);

    return partes;
}

vector<Post> GerenciadorDados::carregarPosts() {
    ifstream in(caminhoPosts);
    vector<Post> posts;
    if (!in){
        return posts;
    }
    
    string linha;
    while (getline(in, linha)) {
        if (linha.empty()) continue;

        int id = 0;
        string tweetEsc;
        string donoEsc;
        
        
        vector<string> campos = split_unescaped(linha, ';');
        
        for (const string& campo : campos) { 
            auto pos = campo.find(':');
            if (pos == string::npos) continue; 

            string chave = campo.substr(0, pos); 
            string valor = campo.substr(pos + 1);

            if (chave == "id") {
                id = stoi(valor);
            } else if (chave == "tweet") {
                tweetEsc = valor;
            } else if (chave == "dono") {
                donoEsc = valor; 
            }
        }

        
        int autorId = 0;
        try { 
            autorId = stoi(unescape(donoEsc));
        } catch (...) { 
            autorId = 0;
        }


        posts.emplace_back(id, autorId, unescape(tweetEsc));
    }
    return posts;
}



void GerenciadorDados::salvarComentarios(const vector<std::pair<int, Comentario>>& lista) {
    if (caminhoComentarios.empty()) {
        return; 
    }
    ofstream out(caminhoComentarios);
    if (!out) {
        throw std::runtime_error("Nao foi possivel abrir arquivo de comentarios para escrita");
    }

    for (int i = 0; i < lista.size(); i++) {
        int tweetId = lista[i].first;                
        const Comentario& c = lista[i].second;      

        out << "id:" << tweetId
            << ";comentario:" << escape(c.getTexto())
            << "\n";
    }
}

vector<pair<int, Comentario>> GerenciadorDados::carregarComentarios() {
        vector<pair<int, Comentario>> listaSaida;
        if (caminhoComentarios.empty()){
            return listaSaida;
        }
        ifstream in(caminhoComentarios);
        if (!in) {
            return listaSaida;
        }

        string linha;
        while (getline(in, linha)) { 
        if (linha.empty()) continue;
        int tweetId = 0;
        string textoEsc; 
        
        auto posId = linha.find("id:"); 
        auto posComm = linha.find(";comentario:");

        if (posId == string::npos || posComm == string::npos) continue;

        string idStr = linha.substr(posId + 3, posComm - (posId + 3));
        tweetId = stoi(idStr);
        textoEsc = linha.substr(posComm + string(";comentario:").size());


        Comentario c(tweetId, 0, unescape(textoEsc));
        listaSaida.emplace_back(tweetId, c);
    }
    return listaSaida;
}

