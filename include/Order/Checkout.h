#pragma once
#include "Menu/Menu.h"
#include "Order/Order.h"
#include <string>
#include <vector>

struct UserPreferences {
    std::vector<std::string> avoidAllergens;
    bool vegetarianOnly = false;
    int maxSpicyLevel = 3;
};

struct CheckoutLine {
    int itemId = 0;
    std::string name;
    int unitPrice = 0;
    int quantity = 0;
    int lineTotal = 0;
    bool vegetarian = false;
    int spicyLevel = 0;
    std::vector<std::string> allergens;
};

enum class WarningType {
    Allergen,
    Vegetarian,
    Spicy
};

struct CheckoutWarning {
    WarningType type = WarningType::Allergen;
    int itemId = 0;
    std::string itemName;
    std::string message;
};

struct ComboSuggestion {
    int comboId = 0;
    std::string name;
    int comboPrice = 0;
    int separatePrice = 0;
    int savings = 0;
};

struct DiscountSuggestion {
    bool available = false;
    int ruleId = 0;
    std::string name;
    int amountNeeded = 0;
    int projectedSavings = 0;
};

struct PricingSummary {
    int subtotal = 0;
    int discountAmount = 0;
    std::string appliedDiscountName;
    int deliveryFee = 0;
    int deliveryFeeWaived = 0;
    int total = 0;
    int actualSavings = 0;
};

struct CheckoutResult {
    std::vector<CheckoutLine> lines;
    std::vector<CheckoutWarning> warnings;
    std::vector<ComboSuggestion> comboSuggestions;
    DiscountSuggestion nextDiscount;
    PricingSummary pricing;
    int potentialComboSavings = 0;
};

class Checkout {
public:
    Checkout(const Menu& menu, int deliveryFee);

    CheckoutResult compute(const Order& order, const UserPreferences& preferences) const;

private:
    const Menu& menu_;
    int deliveryFee_;
};
