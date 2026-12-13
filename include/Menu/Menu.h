#pragma once
#include "Menu/MenuItem.h"
#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Combo {
    int id = 0;
    std::string name;
    int price = 0;
    std::vector<int> itemIds;
};

enum class DiscountType {
    SpendThresholdAmountOff,
    SpendThresholdPercentOff,
    FreeDeliveryThreshold
};

struct DiscountRule {
    int id = 0;
    std::string name;
    DiscountType type = DiscountType::SpendThresholdAmountOff;
    int threshold = 0;
    int value = 0;
};

class Menu {
public:
    explicit Menu(std::vector<MenuItem> items = {});

    const MenuItem* findItem(int id) const;
    const std::vector<MenuItem>& items() const { return items_; }
    std::size_t itemCount() const { return items_.size(); }

    void addCombo(const Combo& combo);
    const std::vector<Combo>& combos() const { return combos_; }

    void addDiscount(const DiscountRule& rule);
    const std::vector<DiscountRule>& discounts() const { return discounts_; }

private:
    std::vector<MenuItem> items_;
    std::map<int, std::size_t> itemIndex_;
    std::vector<Combo> combos_;
    std::map<int, std::size_t> comboIndex_;
    std::vector<DiscountRule> discounts_;
    std::map<int, bool> discountIds_;
};
