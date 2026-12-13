#include "Restaurant/RestaurantData.h"
#include <algorithm>
#include <stdexcept>
#include <unordered_set>

RestaurantData::RestaurantData(const std::vector<Restaurant>& restaurants) {
    std::unordered_set<int> seenIds;
    for (const auto& r : restaurants) {
        if (r.id <= 0 || r.deliveryFee < 0 || r.rating < 0 || r.rating > 50) {
            throw std::invalid_argument("Invalid restaurant field value");
        }
        if (!seenIds.insert(r.id).second) {
            throw std::invalid_argument("Duplicate restaurant ID");
        }
    }
    restaurants_ = restaurants;
}

void RestaurantData::setMaxDeliveryFee(int fee) {
    if (fee < 0) {
        throw std::invalid_argument("Max delivery fee must be nonnegative");
    }
    maxDeliveryFee_ = fee;
}

void RestaurantData::setMinRating(int rating) {
    if (rating < 0 || rating > 50) {
        throw std::invalid_argument("Min rating must be between 0 and 50");
    }
    minRating_ = rating;
}

void RestaurantData::clearFilters() {
    maxDeliveryFee_ = -1;
    minRating_ = -1;
}

void RestaurantData::setSortMode(SortMode mode) {
    switch (mode) {
        case SortMode::IdAscending:
        case SortMode::DeliveryFeeAscending:
        case SortMode::RatingDescending:
            sortMode_ = mode;
            break;
        default:
            throw std::invalid_argument("Invalid SortMode");
    }
}

bool RestaurantData::updateRestaurant(int id, int deliveryFee, int rating) {
    if (deliveryFee < 0 || rating < 0 || rating > 50) {
        throw std::invalid_argument("Invalid delivery fee or rating");
    }
    if (id <= 0) {
        return false;
    }
    for (auto& r : restaurants_) {
        if (r.id == id) {
            r.deliveryFee = deliveryFee;
            r.rating = rating;
            return true;
        }
    }
    return false;
}

std::vector<Restaurant> RestaurantData::getFilteredAndSorted() const {
    std::vector<Restaurant> filtered;
    for (const auto& r : restaurants_) {
        if (maxDeliveryFee_ != -1 && r.deliveryFee > maxDeliveryFee_) {
            continue;
        }
        if (minRating_ != -1 && r.rating < minRating_) {
            continue;
        }
        filtered.push_back(r);
    }

    std::sort(filtered.begin(), filtered.end(), [this](const Restaurant& a, const Restaurant& b) {
        switch (sortMode_) {
            case SortMode::IdAscending:
                return a.id < b.id;
            case SortMode::DeliveryFeeAscending:
                if (a.deliveryFee != b.deliveryFee) {
                    return a.deliveryFee < b.deliveryFee;
                }
                return a.id < b.id;
            case SortMode::RatingDescending:
                if (a.rating != b.rating) {
                    return a.rating > b.rating;
                }
                return a.id < b.id;
        }
        return a.id < b.id;
    });

    return filtered;
}
