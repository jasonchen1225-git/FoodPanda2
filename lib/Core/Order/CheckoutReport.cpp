#include "Order/CheckoutReport.h"
#include "Panel/Panel.h"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>

namespace {
constexpr std::size_t kWidth = kInnerWidth;

std::string truncate(const std::string& text, std::size_t maxWidth) {
    if (text.size() <= maxWidth) {
        return text;
    }
    if (maxWidth <= 3) {
        return text.substr(0, maxWidth);
    }
    return text.substr(0, maxWidth - 3) + "...";
}

void content(std::ostream& out, const std::string& text) {
    std::string line = truncate(text, kWidth);
    out << '|' << std::left << std::setw(static_cast<int>(kWidth)) << line << "|\n";
}

void border(std::ostream& out) {
    out << '+' << std::string(kWidth, '-') << "+\n";
}

void sectionHeader(std::ostream& out, const std::string& title) {
    border(out);
    std::size_t pad = title.size() < kWidth ? (kWidth - title.size()) / 2 : 0;
    content(out, std::string(pad, ' ') + title);
}

void twoColumn(std::ostream& out, const std::string& left, const std::string& right) {
    int rightWidth = static_cast<int>(right.size());
    int leftWidth = static_cast<int>(kWidth) - rightWidth - 2;
    if (leftWidth < 0) {
        leftWidth = 0;
    }
    std::ostringstream oss;
    oss << ' ' << std::left << std::setw(leftWidth) << truncate(left, static_cast<std::size_t>(leftWidth))
        << ' ' << right;
    content(out, oss.str());
}

void itemRow(std::ostream& out, const std::string& name, const std::string& qty, const std::string& unit,
             const std::string& total) {
    std::ostringstream oss;
    oss << ' ' << std::left << std::setw(28) << truncate(name, 28)
        << std::right << std::setw(4) << qty
        << std::setw(9) << unit
        << std::setw(9) << total;
    content(out, oss.str());
}
} // namespace

void renderCheckoutReport(std::ostream& out, const CheckoutResult& result) {
    sectionHeader(out, "SMART ORDERING CHECKOUT");
    content(out, " All amounts are in NT$.");
    border(out);
    itemRow(out, "Item", "Qty", "Unit", "Total");
    border(out);

    for (const auto& line : result.lines) {
        itemRow(out, line.name, std::to_string(line.quantity), std::to_string(line.unitPrice),
                std::to_string(line.lineTotal));
    }

    border(out);
    const PricingSummary& pricing = result.pricing;
    twoColumn(out, "Subtotal", std::to_string(pricing.subtotal));
    if (pricing.discountAmount > 0) {
        twoColumn(out, "Discount (" + pricing.appliedDiscountName + ")",
                  "-" + std::to_string(pricing.discountAmount));
    } else {
        twoColumn(out, "Discount", "0");
    }
    if (pricing.deliveryFeeWaived > 0) {
        twoColumn(out, "Delivery fee (waived)", "0");
    } else {
        twoColumn(out, "Delivery fee", std::to_string(pricing.deliveryFee));
    }

    border(out);
    twoColumn(out, "TOTAL", std::to_string(pricing.total));
    twoColumn(out, "You saved", std::to_string(pricing.actualSavings));

    sectionHeader(out, "DIETARY & ALLERGEN CHECK");
    if (result.warnings.empty()) {
        content(out, " No allergen or dietary conflicts detected.");
    } else {
        for (const auto& warning : result.warnings) {
            content(out, " ! " + warning.itemName + ": " + warning.message);
        }
    }

    sectionHeader(out, "MONEY-SAVING SUGGESTIONS");
    bool hasSuggestion = false;
    for (const auto& combo : result.comboSuggestions) {
        std::ostringstream oss;
        oss << " Combo " << combo.comboId << " (" << combo.name << "): " << combo.comboPrice << " vs "
            << combo.separatePrice << ", save " << combo.savings;
        content(out, oss.str());
        hasSuggestion = true;
    }
    if (result.nextDiscount.available) {
        std::ostringstream oss;
        oss << " Add " << result.nextDiscount.amountNeeded << " more to unlock '" << result.nextDiscount.name
            << "' and save " << result.nextDiscount.projectedSavings;
        content(out, oss.str());
        hasSuggestion = true;
    }
    if (result.potentialComboSavings > 0) {
        twoColumn(out, "Potential combo savings", std::to_string(result.potentialComboSavings));
        twoColumn(out, "Total if combos applied",
                  std::to_string(std::max(0, pricing.total - result.potentialComboSavings)));
        hasSuggestion = true;
    }
    if (!hasSuggestion) {
        content(out, " No extra savings found for this order.");
    }

    border(out);
}
