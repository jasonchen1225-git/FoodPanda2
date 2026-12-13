#pragma once
#include <cstddef>
#include <memory>
#include <ostream>
#include <vector>

constexpr std::size_t kInnerWidth = 60;

class Renderable {
public:
    virtual ~Renderable() = default;
    virtual void render(std::ostream& out) const = 0;
};

class Panel : public Renderable {
public:
    Panel() = default;
    Panel(const Panel&) = delete;
    Panel& operator=(const Panel&) = delete;
    Panel(Panel&&) = default;
    Panel& operator=(Panel&&) = default;

    void addComponent(std::unique_ptr<Renderable> child);
    std::size_t childCount() const;
    void render(std::ostream& out) const override;

private:
    std::vector<std::unique_ptr<Renderable>> children_;
};
