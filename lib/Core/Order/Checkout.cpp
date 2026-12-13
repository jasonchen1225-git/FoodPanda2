#include "Order/Checkout.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
std::string toLower(const std::string& value) {
    std::string result = value;
    for (char& c : result) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

int projectedSavings(const DiscountRule& rule, int amount, int deliveryFee) {
    switch (rule.type) {
        case DiscountType::SpendThresholdAmountOff:
            return std::min(rule.value, amount);
        case DiscountType::SpendThresholdPercentOff:
            return static_cast<int>(static_cast<long long>(amount) * rule.value / 100);
        case DiscountType::FreeDeliveryThreshold:
            return deliveryFee;
    }
    return 0;
}
} // namespace

Checkout::Checkout(const Menu& menu, int deliveryFee)
    : menu_(menu), deliveryFee_(deliveryFee) {
    if (deliveryFee < 0) {
        throw std::invalid_argument("Delivery fee must be nonnegative");
    }
}

CheckoutResult Checkout::compute(const Order& order, const UserPreferences& preferences) const {
    if (preferences.maxSpicyLevel < 0 || preferences.maxSpicyLevel > 3) {
        throw std::invalid_argument("Max spicy level must be between 0 and 3");
    }

    CheckoutResult result;

    std::vector<std::string> avoidAllergens;
    for (const auto& allergen : preferences.avoidAllergens) {
        avoidAllergens.push_back(toLower(allergen));
    }

    for (const auto& line : order.lines()) {
        const MenuItem* item = menu_.findItem(line.itemId);
        if (item == nullptr) {
            throw std::invalid_argument("Order references unknown menu item id");
        }

        CheckoutLine checkoutLine;
        checkoutLine.itemId = item->id;
        checkoutLine.name = item->name;
        checkoutLine.unitPrice = item->price;
        checkoutLine.quantity = line.quantity;
        checkoutLine.lineTotal = item->price * line.quantity;
        checkoutLine.vegetarian = item->vegetarian;
        checkoutLine.spicyLevel = item->spicyLevel;
        checkoutLine.allergens = item->allergens;
        result.pricing.subtotal += checkoutLine.lineTotal;
        result.lines.push_back(std::move(checkoutLine));

        if (preferences.vegetarianOnly && !item->vegetarian) {
            result.warnings.push_back(CheckoutWarning{WarningType::Vegetarian, item->id, item->name,
                                                      "Not vegetarian"});
        }
        if (item->spicyLevel > preferences.maxSpicyLevel) {
            result.warnings.push_back(
                CheckoutWarning{WarningType::Spicy, item->id, item->name,
                                "Spicy level " + std::to_string(item->spicyLevel) + " exceeds limit " +
                                    std::to_string(preferences.maxSpicyLevel)});
        }
        for (const auto& allergen : item->allergens) {
            if (std::find(avoidAllergens.begin(), avoidAllergens.end(), toLower(allergen)) !=
                avoidAllergens.end()) {
                result.warnings.push_back(CheckoutWarning{WarningType::Allergen, item->id, item->name,
                                                          "Contains flagged allergen: " + allergen});
                break;
            }
        }
    }

    for (const auto& combo : menu_.combos()) {
        int separatePrice = 0;
        bool allPresent = true;
        for (int itemId : combo.itemIds) {
            bool found = false;
            for (const auto& line : order.lines()) {
                if (line.itemId == itemId && line.quantity > 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                allPresent = false;
                break;
            }
            separatePrice += menu_.findItem(itemId)->price;
        }

        if (allPresent && combo.price < separatePrice) {
            ComboSuggestion suggestion;
            suggestion.comboId = combo.id;
            suggestion.name = combo.name;
            suggestion.comboPrice = combo.price;
            suggestion.separatePrice = separatePrice;
            suggestion.savings = separatePrice - combo.price;
            result.comboSuggestions.push_back(suggestion);
        }
    }

    std::sort(result.comboSuggestions.begin(), result.comboSuggestions.end(),
              [](const ComboSuggestion& a, const ComboSuggestion& b) {
                  if (a.savings != b.savings) {
                      return a.savings > b.savings;
                  }
                  return a.comboId < b.comboId;
              });

    for (const auto& suggestion : result.comboSuggestions) {
        result.potentialComboSavings += suggestion.savings;
    }

    const int subtotal = result.pricing.subtotal;

    const DiscountRule* bestRule = nullptr;
    int bestSavings = 0;
    for (const auto& rule : menu_.discounts()) {
        if (subtotal < rule.threshold) {
            continue;
        }
        int savings = projectedSavings(rule, subtotal, deliveryFee_);
        if (savings > bestSavings ||
            (savings == bestSavings && savings > 0 && bestRule != nullptr && rule.id < bestRule->id)) {
            bestRule = &rule;
            bestSavings = savings;
        }
    }

    if (bestRule != nullptr && bestSavings > 0) {
        result.pricing.appliedDiscountName = bestRule->name;
        if (bestRule->type == DiscountType::FreeDeliveryThreshold) {
            result.pricing.deliveryFeeWaived = bestSavings;
        } else {
            result.pricing.discountAmount = bestSavings;
        }
    }

    const DiscountRule* nextRule = nullptr;
    int nextNeeded = -1;
    int nextProjected = 0;
    for (const auto& rule : menu_.discounts()) {
        if (subtotal >= rule.threshold) {
            continue;
        }
        int needed = rule.threshold - subtotal;
        int projected = projectedSavings(rule, rule.threshold, deliveryFee_);
        if (nextNeeded < 0 || needed < nextNeeded ||
            (needed == nextNeeded && projected > nextProjected)) {
            nextRule = &rule;
            nextNeeded = needed;
            nextProjected = projected;
        }
    }

    if (nextRule != nullptr) {
        result.nextDiscount.available = true;
        result.nextDiscount.ruleId = nextRule->id;
        result.nextDiscount.name = nextRule->name;
        result.nextDiscount.amountNeeded = nextNeeded;
        result.nextDiscount.projectedSavings = nextProjected;
    }

    result.pricing.deliveryFee = deliveryFee_;
    int deliveryCharged = deliveryFee_ - result.pricing.deliveryFeeWaived;
    result.pricing.total = subtotal - result.pricing.discountAmount + deliveryCharged;
    result.pricing.actualSavings = result.pricing.discountAmount + result.pricing.deliveryFeeWaived;

    return result;
}
