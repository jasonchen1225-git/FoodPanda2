#include "Panel/Component/Title.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include <utility>

Title::Title(std::string text) : text_(std::move(text)) {}

void Title::render(std::ostream& out) const {
    Border(' ').render(out);
    CenteredText(text_).render(out);
    Border('|').render(out);
}
