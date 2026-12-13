#include "Panel/Component/CenteredText.h"
#include <utility>

CenteredText::CenteredText(std::string text) : text_(std::move(text)) {}

void CenteredText::render(std::ostream& out) const {
    if (text_.size() < kInnerWidth) {
        std::size_t pad = kInnerWidth - text_.size();
        std::size_t left = pad / 2;
        std::size_t right = pad - left;
        out << '|' << std::string(left, ' ') << text_ << std::string(right, ' ') << "|\n";
    } else {
        out << '|' << text_ << "|\n";
    }
}
