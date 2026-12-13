#pragma once
#include "Panel/Panel.h"
#include <string>

class CenteredText : public Renderable {
public:
    explicit CenteredText(std::string text);
    void render(std::ostream& out) const override;

private:
    std::string text_;
};
