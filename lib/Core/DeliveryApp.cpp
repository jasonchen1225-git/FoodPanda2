#include "DeliveryApp.h"
#include <memory>
#include <utility>

DeliveryApp::DeliveryApp(const std::vector<Restaurant>& restaurants, int pageSize)
    : data_(restaurants) {
    auto panelPtr = std::make_unique<RestaurantPanel>(data_, pageSize);
    restaurantPanel_ = panelPtr.get();
    screen_.addComponent(std::move(panelPtr));
}
