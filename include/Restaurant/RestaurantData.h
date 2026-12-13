#pragma once
#include "Restaurant/Restaurant.h"
#include <vector>

enum class SortMode {
    IdAscending,
    DeliveryFeeAscending,
    RatingDescending
};

class RestaurantData {
public:
    explicit RestaurantData(const std::vector<Restaurant>& restaurants = {});

    void setMaxDeliveryFee(int fee);
    void setMinRating(int rating);
    void clearFilters();

    int getMaxDeliveryFee() const { return maxDeliveryFee_; }
    int getMinRating() const { return minRating_; }

    void setSortMode(SortMode mode);
    SortMode getSortMode() const { return sortMode_; }

    bool updateRestaurant(int id, int deliveryFee, int rating);
    std::vector<Restaurant> getFilteredAndSorted() const;

private:
    std::vector<Restaurant> restaurants_;
    int maxDeliveryFee_ = -1;
    int minRating_ = -1;
    SortMode sortMode_ = SortMode::IdAscending;
};
