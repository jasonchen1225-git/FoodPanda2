#include "Menu/Menu.h"
#include <stdexcept>
#include <unordered_set>
#include <utility>

Menu::Menu(std::vector<MenuItem> items) {
    std::unordered_set<int> seenIds;
    for (const auto& item : items) {
        if (item.id <= 0) {
            throw std::invalid_argument("Menu item id must be positive");
        }
        if (item.name.empty()) {
            throw std::invalid_argument("Menu item name must not be empty");
        }
        if (item.price < 0) {
            throw std::invalid_argument("Menu item price must be nonnegative");
        }
        if (item.spicyLevel < 0 || item.spicyLevel > 3) {
            throw std::invalid_argument("Spicy level must be between 0 and 3");
        }
        if (!seenIds.insert(item.id).second) {
            throw std::invalid_argument("Duplicate menu item id");
        }
    }

    items_ = std::move(items);
    for (std::size_t i = 0; i < items_.size(); ++i) {
        itemIndex_[items_[i].id] = i;
    }
}

const MenuItem* Menu::findItem(int id) const {
    auto it = itemIndex_.find(id);
    if (it == itemIndex_.end()) {
        return nullptr;
    }
    return &items_[it->second];
}

void Menu::addCombo(const Combo& combo) {
    if (combo.id <= 0) {
        throw std::invalid_argument("Combo id must be positive");
    }
    if (combo.name.empty()) {
        throw std::invalid_argument("Combo name must not be empty");
    }
    if (combo.price < 0) {
        throw std::invalid_argument("Combo price must be nonnegative");
    }
    if (combo.itemIds.empty()) {
        throw std::invalid_argument("Combo must contain at least one item");
    }
    if (comboIndex_.count(combo.id) != 0) {
        throw std::invalid_argument("Duplicate combo id");
    }
    for (int itemId : combo.itemIds) {
        if (findItem(itemId) == nullptr) {
            throw std::invalid_argument("Combo references unknown menu item id");
        }
    }

    comboIndex_[combo.id] = combos_.size();
    combos_.push_back(combo);
}

void Menu::addDiscount(const DiscountRule& rule) {
    if (rule.id <= 0) {
        throw std::invalid_argument("Discount id must be positive");
    }
    if (rule.name.empty()) {
        throw std::invalid_argument("Discount name must not be empty");
    }
    if (rule.threshold < 0) {
        throw std::invalid_argument("Discount threshold must be nonnegative");
    }
    if (rule.value < 0) {
        throw std::invalid_argument("Discount value must be nonnegative");
    }
    if (rule.type == DiscountType::SpendThresholdPercentOff && rule.value > 100) {
        throw std::invalid_argument("Percent discount value must be between 0 and 100");
    }
    if (discountIds_.count(rule.id) != 0) {
        throw std::invalid_argument("Duplicate discount id");
    }

    discountIds_[rule.id] = true;
    discounts_.push_back(rule);
}
