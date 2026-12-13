#include "GetMenuData.h"
#include "Menu/Menu.h"
#include "Order/Checkout.h"
#include "Order/CheckoutReport.h"
#include "Order/Order.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void setupCombosAndDiscounts(Menu& menu) {
    menu.addCombo(Combo{1, "Beef Noodle + Bubble Tea", 230, {1, 6}});
    menu.addCombo(Combo{2, "Dumplings + Green Tea", 155, {4, 7}});
    menu.addCombo(Combo{3, "Chicken + Rice + Tea Trio", 380, {3, 5, 6}});
    menu.addCombo(Combo{4, "Veggie Feast", 360, {2, 4, 15}});

    menu.addDiscount(
        DiscountRule{1, "Spend 300 save 40", DiscountType::SpendThresholdAmountOff, 300, 40});
    menu.addDiscount(
        DiscountRule{2, "Spend 500 save 10%", DiscountType::SpendThresholdPercentOff, 500, 10});
    menu.addDiscount(
        DiscountRule{3, "Spend 400 free delivery", DiscountType::FreeDeliveryThreshold, 400, 0});
    menu.addDiscount(
        DiscountRule{4, "Spend 800 save 120", DiscountType::SpendThresholdAmountOff, 800, 120});
}

Order buildSampleOrder() {
    Order order;
    order.addItem(1, 1);
    order.addItem(3, 1);
    order.addItem(6, 1);
    return order;
}

std::vector<std::string> splitList(const std::string& value) {
    std::vector<std::string> result;
    std::size_t start = 0;
    while (start <= value.size()) {
        std::size_t pos = value.find(',', start);
        std::string token =
            (pos == std::string::npos) ? value.substr(start) : value.substr(start, pos - start);
        if (!token.empty()) {
            result.push_back(token);
        }
        if (pos == std::string::npos) {
            break;
        }
        start = pos + 1;
    }
    return result;
}
} // namespace

int main(int argc, char** argv) {
    try {
        Menu menu(getMenuData("data/menu.csv"));
        setupCombosAndDiscounts(menu);

        int deliveryFee = 30;
        UserPreferences preferences;
        preferences.avoidAllergens = {"peanut"};
        preferences.maxSpicyLevel = 2;

        Order order;
        bool hasExplicitItems = false;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--fee") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("--fee requires a value");
                }
                deliveryFee = std::stoi(argv[++i]);
            } else if (arg == "--max-spicy") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("--max-spicy requires a value");
                }
                preferences.maxSpicyLevel = std::stoi(argv[++i]);
            } else if (arg == "--veg") {
                preferences.vegetarianOnly = true;
            } else if (arg == "--avoid") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("--avoid requires a value");
                }
                preferences.avoidAllergens = splitList(argv[++i]);
            } else {
                std::size_t colon = arg.find(':');
                if (colon == std::string::npos) {
                    throw std::invalid_argument("Invalid item argument (expected id:qty): " + arg);
                }
                int itemId = std::stoi(arg.substr(0, colon));
                int quantity = std::stoi(arg.substr(colon + 1));
                order.addItem(itemId, quantity);
                hasExplicitItems = true;
            }
        }

        if (!hasExplicitItems) {
            order = buildSampleOrder();
        }

        Checkout checkout(menu, deliveryFee);
        CheckoutResult result = checkout.compute(order, preferences);
        renderCheckoutReport(std::cout, result);
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
