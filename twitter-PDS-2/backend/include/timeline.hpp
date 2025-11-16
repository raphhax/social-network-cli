#ifndef TIMELINE_HPP
#define TIMELINE_HPP

#include <memory>
#include <vector>  
#include "post.hpp"

class Timeline {
private:
    std::vector<std::shared_ptr<Post>> posts;

public:
    Timeline() = default;

    void addPost(std::shared_ptr<Post> post);
    bool removePost(int id);
    std::shared_ptr<Post> getPost(int id) const;
    const std::vector<std::shared_ptr<Post>>& getAllPosts() const;
};

#endif