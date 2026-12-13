#include "Panel/Component/StatusBar.h"
#include <string>

StatusBar::StatusBar(const RestaurantData& data) : data_(data) {}

void StatusBar::render(std::ostream& out) const {
    std::string modeStr;
    switch (data_.getSortMode()) {
        case SortMode::IdAscending:
            modeStr = "ID ascending";
            break;
        case SortMode::DeliveryFeeAscending:
            modeStr = "Fee ascending";
            break;
        case SortMode::RatingDescending:
            modeStr = "Rating descending";
            break;
    }

    out << "Max fee: " << data_.getMaxDeliveryFee()
        << " | Min rating: " << data_.getMinRating() << " (-1 = off)"
        << " | Sort: " << modeStr << '\n';
}
