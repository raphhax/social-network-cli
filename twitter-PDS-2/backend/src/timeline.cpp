#include "timeline.hpp"

Timeline::Timeline(int idUsuario) : idUsuario(idUsuario) {
}

void Timeline::adicionarPost(const Post& post) {
    this->postsVisiveis.push_front(post);
}

const std::deque<Post>& Timeline::getPostsVisiveis() const {
    return this->postsVisiveis;
}