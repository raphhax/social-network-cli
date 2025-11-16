#include "timeline.hpp"

void Timeline::addPost(std::shared_ptr<Post> post) {
posts.push_back(std::move(post));
}