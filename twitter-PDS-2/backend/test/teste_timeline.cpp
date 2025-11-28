/*#include "doctest.h"
#include "timeline.hpp"
#include "post.hpp"

#include <vector>

TEST_CASE("Testes da Classe Timeline") {

    SUBCASE("Uma nova Timeline deve iniciar vazia") {
        Timeline tl(1);
        CHECK(tl.getPostsVisiveis().empty());
    }

    SUBCASE("Adicionar posts e verificar a ordem correta (mais recente primeiro)") {
        Timeline tl(10);
        Post p1(101, 10, "1. Este é o primeiro post."); 
        Post p2(102, 10, "2. Este é o segundo post.");  

        tl.adicionarPost(p1); 
        tl.adicionarPost(p2); 

        auto posts = tl.getPostsVisiveis();
        CHECK(posts.size() == 2);

        CHECK(posts[0].getId() == 102);
        
        CHECK(posts[1].getId() == 101);
    }
}*/