#include "gerenciadorDeDados.hpp"
using namespace std;



// construtores
GerenciadorDados::GerenciadorDados(const string& usuarios,const string& posts)
: caminhoUsuarios(usuarios), caminhoPosts(posts) {}


GerenciadorDados::GerenciadorDados(const string& usuarios,const string& posts,const string& comentarios)
: caminhoUsuarios(usuarios), caminhoPosts(posts), caminhoComentarios(comentarios) {}


// Decide o que fazer caso um usuario digite caracteres que podem dar problema
//Ao gravar tweets por exemplo, ; e : são usados pra separar campos.
//Se o usuario digita esses caracteres da problema
string GerenciadorDados::escape(const string& s) {
    //const & recebe por referencia e não deixa alterar dentro da função
    string saida;

    //olha cada caractere da string original e decide o que fazer
    for (char c : s) {
        switch (c) {
            case ';':
                saida += "\\;"; // ; vira \\;
                break; 
            case ':':
                saida += "\\:";
                break;
            case '\n':
                saida += "\\n";// cada tweet é gravado em uma unica linha no txt,se o tweet do usuario tem \n isso faz quebrar linha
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

//funcao inversa do escape.Transforma de volta o texto
    string GerenciadorDados::unescape(const string& s) {
        string saida;
        for (int i = 0; i < s.size(); i++) {
            //se o caractere atual é barra invertida e tem mais alguma coisa depois
            if (s[i] == '\\' && i + 1 < s.size()) {
                //pega o caractere depois da barra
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


// USUÁRIOS

void GerenciadorDados::salvarUsuarios(const vector<Usuario>& usuarios) {
    //cria objeto pra escrever em caminhoUsuarios
    ofstream out(caminhoUsuarios);
    //se deu problema lança erro
    if (!out){
        throw runtime_error("Nao foi possivel abrir arquivo de usuarios para escrita");
    }
    

    //pra cada usuario u,use uma referencia dele(mas nao altera por causa do const)
    for (const Usuario& u : usuarios){
        // Formato: nome:<nome>
        out << "nome:" << escape(u.getNome()) << "\n";
    }
}

vector<Usuario> GerenciadorDados::carregarUsuarios() {
    //cria objeto de leitura
    ifstream in(caminhoUsuarios);
    vector<Usuario> usuarios;
    if (!in) return usuarios; // arquivo pode não existir ainda,retorna vetor vazio

    string linha;
    int proxId = 1; // atribui IDs sequenciais ao carregar, pois o arquivo guarda apenas o nome
    while (getline(in, linha)) { //le uma linha inteira do arquivo e ganha em linha
        if (linha.rfind("nome:", 0) == 0) { //verifica se linha começa com nome
            string nome = unescape(linha.substr(5));//pula os 4 primeiros char de 'nome',e pega o nome do usuario(ou seja começa no 5 e vai ate o fim)
            usuarios.emplace_back(proxId++, nome, string{}, string{});//cria o usuario dentro do vetor.
            //Sempre soma 1 ao id,mas é var++(so faz isso depois de passar proxId)
        }
    }

    return usuarios;
}

// POSTS
void GerenciadorDados::salvarPosts(const vector<Post>& posts) {
    ofstream out(caminhoPosts);//abre arquivo,se der erro lança excessao
    if (!out){
        throw runtime_error("Nao foi possivel abrir arquivo de posts para escrita");
    }

    //pra cada Post p,usa uma referencia dele(mas nao altera por causa do const)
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

//Funcao percorre string s e separa ela sempre que encontra o caractere separador(mas sem separar quando char faz parte do texto)
vector<string> split_unescaped(const string& s, char sep) {
    vector<string> partes; //guarda todos os pedaços
    string atual; //guarda o pedaco atual
    bool esc = false;  //variavel pra saber se o caracter anterior e barra invertida

    //percorre cada caracter da string
    for (int i = 0; i < s.size(); i++) {
        //pega caracter atual
        char c = s[i];
        if (esc) { //se o caracter anterior era barra invertida
            //entao o caractere atual deve ser tratado como literal,e nao separador
            atual.push_back(c);//adiciona c em atual
            esc = false;
            continue; //vai pro proximo
        }
        if (c == '\\') {//se o caracter atual for barra invertida(ou seja inicio de sequencia de escape)
            esc = true; //proximo char deve ser tratado de forma especial
            atual.push_back('\\'); //add a propria barra
            continue; //vai pro proximo
        }
        //determina onde um campo termina e outro começa
        if (c == sep) { //se o caracter atual for separador
            partes.push_back(atual);//partes recebe a string atual
            atual.clear();//limpa o conteudo de atual pra começar de novo
        } else {
            atual.push_back(c);//adiciona o char em atual
        }
    }
    //salva o ultimo pedaco
    partes.push_back(atual);

    return partes;
}

vector<Post> GerenciadorDados::carregarPosts() {
    ifstream in(caminhoPosts);//abre arquivo pra ler.
    vector<Post> posts;//cria vetor de post
    if (!in){
        return posts;//se arquivo ta vazio ou nao existe,retorna vetor vazio
    }
    
    string linha;
    //le cada linha do arquivo
    while (getline(in, linha)) {// Esperado: id:<id>;tweet:<texto>;dono:<dono>;qt_comentario:<n>;qt_curtida:<m>
        if (linha.empty()) continue;

        int id = 0;
        string tweetEsc;
        string donoEsc;
        
        //pega os campos da linha
        vector<string> campos = split_unescaped(linha, ';');
        //Exemplo: ["id:1", "tweet:Oi; tudo bem", "dono:5"]
        for (const string& campo : campos) { //percorre cada campo
            auto pos = campo.find(':');//procura o primeiro : e retorna seu indice
            if (pos == string::npos) continue; //a funcao retorna esse npos,caso nao encontre :

            string chave = campo.substr(0, pos); //separa chave e valor
            string valor = campo.substr(pos + 1);

            if (chave == "id") {
                //converte string pra num
                id = stoi(valor);
            } else if (chave == "tweet") {
                tweetEsc = valor;
            } else if (chave == "dono") {
                donoEsc = valor; // pressupomos que é o id do autor em string
            }
        }

        
        int autorId = 0;
        try { 
            autorId = stoi(unescape(donoEsc));
        } catch (...) { 
            autorId = 0;
        }


        //cria variavel post e adiciona em posts
        posts.emplace_back(id, autorId, unescape(tweetEsc));
    }
    return posts;
}


// COMENTÁRIOS (por tweetId)

//salvar os comentarios.Recebe vetor de pares id do tweet e o comentario em si
void GerenciadorDados::salvarComentarios(const vector<std::pair<int, Comentario>>& lista) {
    if (caminhoComentarios.empty()) {
        return; // nada a fazer
    }
    ofstream out(caminhoComentarios);
    if (!out) {
        throw std::runtime_error("Nao foi possivel abrir arquivo de comentarios para escrita");
    }

    for (int i = 0; i < lista.size(); i++) {
        int tweetId = lista[i].first;                // pega o id do tweet
        const Comentario& c = lista[i].second;       // pega o objeto Comentario

        out << "id:" << tweetId
            << ";comentario:" << escape(c.getTexto())
            << "\n";
    }
}

//le o arquivo de comentario e retorna vetor do tipo { tweetId, Comentario }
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
        while (getline(in, linha)) { //le a linha do comentario
        if (linha.empty()) continue;
        int tweetId = 0;
        string textoEsc; //guarda o texto do comentario
        
        //pega a posicao de onde esta os campos id e comentario
        auto posId = linha.find("id:"); 
        auto posComm = linha.find(";comentario:");

        //se teve posicao invalida vai pra proxima linha
        if (posId == string::npos || posComm == string::npos) continue;

        //pega comentario e id do autor
        string idStr = linha.substr(posId + 3, posComm - (posId + 3));
        tweetId = stoi(idStr);
        textoEsc = linha.substr(posComm + string(";comentario:").size());


        // Para instanciar Comentario, precisa de (id, idAutor, texto). Aqui não tem autor.
        // Coloca idAutor = 0 por padrão.
        Comentario c(/*id=*/tweetId, /*idAutor=*/0, /*texto=*/unescape(textoEsc));
        listaSaida.emplace_back(tweetId, c);
    }
    return listaSaida;
}

