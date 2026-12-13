#include "Panel/Component/Border.h"
#include <string>

Border::Border(char edge) : edge_(edge) {}

void Border::render(std::ostream& out) const {
    out << edge_ << std::string(kInnerWidth, '-') << edge_ << '\n';
}
