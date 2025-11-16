#ifndef TIMELINE_HPP
#define TIMELINE_HPP

#include <memory>
#include <vector>  
#include "post.hpp"

class Timeline {
private:
    std::vector<std::shared_ptr<Post>> posts;

public:
    Timeline(int idUsuario);
    void adicionarPost(const Post& post);
    
    const std::vector<Post>& getPostsVisiveis() const;
};

#endif