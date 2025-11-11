#ifndef TIMELINE_HPP
#define TIMELINE_HPP

#include <vector>  
#include "post.hpp"

class Timeline {
private:
    int idUsuario;
    std::vector<Post> postsVisiveis; 

public:
    Timeline(int idUsuario);
    void adicionarPost(const Post& post);
    
    // O tipo de retorno aqui também muda para refletir a variável
    const std::vector<Post>& getPostsVisiveis() const;
};

#endif