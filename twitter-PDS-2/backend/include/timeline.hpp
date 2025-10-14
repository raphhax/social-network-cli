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

    void atualizarTimeline();
    void mostrarPostsGerais() const;
    void mostrarPostsSeguindo(const std::vector<int>& idsSeguindo) const;
    void mostrarPerfilUsuario(int idUsuario) const;
};

#endif
