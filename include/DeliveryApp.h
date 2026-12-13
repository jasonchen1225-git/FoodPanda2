#pragma once
#include "Panel/Panel.h"
#include "Panel/Restaurant/RestaurantPanel.h"
#include "Restaurant/RestaurantData.h"
#include <ostream>
#include <string>
#include <vector>

class DeliveryApp {
public:
    explicit DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize = 5);

    DeliveryApp(const DeliveryApp&) = delete;
    DeliveryApp& operator=(const DeliveryApp&) = delete;

    RestaurantData& data() { return data_; }
    const RestaurantData& data() const { return data_; }

    RestaurantList& table() { return restaurantPanel_->table(); }
    const RestaurantList& table() const { return restaurantPanel_->table(); }

    void setMessage(const std::string& message) { restaurantPanel_->setMessage(message); }

    Panel& screen() { return screen_; }
    const Panel& screen() const { return screen_; }

    void render(std::ostream& out) const { screen_.render(out); }

private:
    RestaurantData data_;
    Panel screen_;
    RestaurantPanel* restaurantPanel_ = nullptr;
};
