#pragma once
#include "Panel/Panel.h"
#include <string>

class Title : public Renderable {
public:
    explicit Title(std::string text);
    void render(std::ostream& out) const override;

private:
    std::string text_;
};
