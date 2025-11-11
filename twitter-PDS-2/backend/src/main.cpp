#include <cstdio> 
#include <ctime>   
#include <mutex>   

#include <vector>
#include "usuario.hpp"
#include "post.hpp"
#include "timeline.hpp"
#include "gerenciadorDeDados.hpp"
#include "autenticacao.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"


int main(){

    std::string comando;
    bool ativo = 1;

    while(ativo){
        std::cin >> comando;
        if(comando == "criar_post"){
            std::cout << "" << std::endl;

        }else if(comando == ""){

        }else if(comando == ""){            

        }else if(comando == ""){

        }else if(comando == ""){

        }else if(comando == ""){

        }else{

        }
    }

    return 0;
}