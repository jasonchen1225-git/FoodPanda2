#pragma once
#include "Panel/Panel.h"
#include <string>

class CommandBar : public Renderable {
public:
    explicit CommandBar(std::string message = "");
    void setMessage(std::string message);
    void render(std::ostream& out) const override;

private:
    std::string message_;
};
