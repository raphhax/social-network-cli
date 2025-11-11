#ifndef TIMELINE_HPP
#define TIMELINE_HPP

#include <deque>
#include "post.hpp"

class Timeline {
private:
    int idUsuario;
    std::deque<Post> postsVisiveis;

public:
    Timeline(int idUsuario);
    void adicionarPost(const Post& post);
    const std::deque<Post>& getPostsVisiveis() const;
};

#endif