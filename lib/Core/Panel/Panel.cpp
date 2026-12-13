#include "Panel/Panel.h"
#include <stdexcept>
#include <utility>

void Panel::addComponent(std::unique_ptr<Renderable> child) {
    if (!child) {
        throw std::invalid_argument("Cannot add null child to Panel");
    }
    children_.push_back(std::move(child));
}

std::size_t Panel::childCount() const {
    return children_.size();
}

void Panel::render(std::ostream& out) const {
    for (const auto& child : children_) {
        child->render(out);
    }
}
