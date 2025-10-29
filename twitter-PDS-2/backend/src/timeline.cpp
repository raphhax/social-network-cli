#include "timeline.hpp"

Timeline::Timeline(int idUsuario) {
    this->idUsuario = idUsuario;
}

void Timeline::adicionarPost(const Post& post) {
    this->postsVisiveis.insert(this->postsVisiveis.begin(), post);
}

const std::vector<Post>& Timeline::getPostsVisiveis() const {
    return this->postsVisiveis;
}