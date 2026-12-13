#include "Panel/Restaurant/RestaurantList.h"
#include "Panel/Component/Border.h"
#include "Panel/Component/CenteredText.h"
#include <algorithm>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

void TableHeader::render(std::ostream& out) const {
    out << "| " << std::left << std::setw(10) << "ID"
        << " | " << std::left << std::setw(24) << "Restaurant"
        << " | " << std::right << std::setw(9) << "Fee"
        << " | " << std::right << std::setw(6) << "Rating"
        << " |\n";
}

RestaurantRow::RestaurantRow(Restaurant restaurant)
    : restaurant_(std::move(restaurant)) {}

void RestaurantRow::render(std::ostream& out) const {
    std::string shortName = restaurant_.name.substr(0, 24);
    std::ostringstream ratingSs;
    ratingSs << (restaurant_.rating / 10) << '.' << (restaurant_.rating % 10);

    out << "| " << std::right << std::setw(10) << restaurant_.id
        << " | " << std::left << std::setw(24) << shortName
        << " | " << std::right << std::setw(9) << restaurant_.deliveryFee
        << " | " << std::right << std::setw(6) << ratingSs.str()
        << " |\n";
}

RestaurantList::RestaurantList(const RestaurantData& data, int pageSize)
    : data_(data), pageSize_(pageSize), currentPage_(1) {
    if (pageSize < 1 || pageSize > 8) {
        throw std::invalid_argument("pageSize must be between 1 and 8");
    }
}

int RestaurantList::getTotalPages() const {
    auto items = data_.getFilteredAndSorted();
    if (items.empty()) {
        return 1;
    }
    return static_cast<int>((items.size() + static_cast<std::size_t>(pageSize_) - 1) /
                            static_cast<std::size_t>(pageSize_));
}

int RestaurantList::getCurrentPage() const {
    int total = getTotalPages();
    return std::min(currentPage_, total);
}

void RestaurantList::nextPage() {
    int total = getTotalPages();
    int cur = getCurrentPage();
    if (cur < total) {
        currentPage_ = cur + 1;
    } else {
        currentPage_ = total;
    }
}

void RestaurantList::prevPage() {
    int cur = getCurrentPage();
    if (cur > 1) {
        currentPage_ = cur - 1;
    } else {
        currentPage_ = 1;
    }
}

void RestaurantList::firstPage() {
    currentPage_ = 1;
}

std::vector<Restaurant> RestaurantList::getCurrentItems() const {
    auto items = data_.getFilteredAndSorted();
    if (items.empty()) {
        return {};
    }
    int cur = getCurrentPage();
    std::size_t start = static_cast<std::size_t>((cur - 1) * pageSize_);
    if (start >= items.size()) {
        return {};
    }
    std::size_t end = std::min(start + static_cast<std::size_t>(pageSize_), items.size());
    return std::vector<Restaurant>(items.begin() + start, items.begin() + end);
}

void RestaurantList::render(std::ostream& out) const {
    Panel panel;
    panel.addComponent(std::make_unique<TableHeader>());
    panel.addComponent(std::make_unique<Border>('|'));

    auto items = getCurrentItems();
    if (items.empty()) {
        panel.addComponent(std::make_unique<CenteredText>("No matching restaurants"));
    } else {
        for (const auto& r : items) {
            panel.addComponent(std::make_unique<RestaurantRow>(r));
        }
    }

    panel.addComponent(std::make_unique<Border>('|'));
    panel.addComponent(std::make_unique<CenteredText>(
        "Page " + std::to_string(getCurrentPage()) + " / " + std::to_string(getTotalPages())));
    panel.addComponent(std::make_unique<Border>(' '));

    panel.render(out);
}
