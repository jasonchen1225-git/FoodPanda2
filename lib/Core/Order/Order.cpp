#include "Order/Order.h"
#include <algorithm>
#include <stdexcept>

void Order::addItem(int itemId, int quantity) {
    if (itemId <= 0) {
        throw std::invalid_argument("Item id must be positive");
    }
    if (quantity <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
    for (auto& line : lines_) {
        if (line.itemId == itemId) {
            line.quantity += quantity;
            return;
        }
    }
    lines_.push_back(OrderLine{itemId, quantity});
}

void Order::removeItem(int itemId) {
    lines_.erase(std::remove_if(lines_.begin(), lines_.end(),
                                [itemId](const OrderLine& line) { return line.itemId == itemId; }),
                 lines_.end());
}

void Order::clear() {
    lines_.clear();
}
