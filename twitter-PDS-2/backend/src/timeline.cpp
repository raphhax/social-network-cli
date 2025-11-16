#include "timeline.hpp"

Timeline::Timeline() : id_Usuario(0) {
}

Timeline::Timeline(int idUsuario):id_Usuario(idUsuario) {
}

void Timeline::addPost(std::shared_ptr<Post> post) {
    posts.push_back(std::move(post));
}

bool Timeline::removePost(int id) {
    for (auto it = posts.begin(); it != posts.end(); ++it) {
        if ((*it)->getId() == id) {
            posts.erase(it);
            return true;
        }
    }
    return false;
}

std::shared_ptr<Post> Timeline::getPost(int id) const {
    for (auto& p : posts) {
        if (p->getId() == id) {
            return p;
        }
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Post>>& Timeline::getAllPosts() const {
    return posts;
}