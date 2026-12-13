#pragma once
#include "Panel/Panel.h"

class Border : public Renderable {
public:
    explicit Border(char edge);
    void render(std::ostream& out) const override;

private:
    char edge_;
};
