#include "Panel/Component/CommandBar.h"
#include <utility>

CommandBar::CommandBar(std::string message) : message_(std::move(message)) {}

void CommandBar::setMessage(std::string message) {
    message_ = std::move(message);
}

void CommandBar::render(std::ostream& out) const {
    out << "\n[n] next page        [p] previous page   [q] quit\n"
           "[fee N] max fee      [rating N] min rating [clear] reset filters\n"
           "[sort id/fee/rating] sort  [update ID FEE RATING] update restaurant\n"
           ">> "
        << message_ << "\n\ncommand> ";
}
