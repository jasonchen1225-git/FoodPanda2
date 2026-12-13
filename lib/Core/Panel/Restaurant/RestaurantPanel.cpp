#include "Panel/Restaurant/RestaurantPanel.h"
#include "Panel/Component/StatusBar.h"
#include "Panel/Component/Title.h"
#include <memory>
#include <utility>

RestaurantPanel::RestaurantPanel(const RestaurantData& data, int pageSize) {
    addComponent(std::make_unique<Title>("FoodPanda Restaurant Browser"));

    auto tablePtr = std::make_unique<RestaurantList>(data, pageSize);
    table_ = tablePtr.get();
    addComponent(std::move(tablePtr));

    addComponent(std::make_unique<StatusBar>(data));

    auto cmdPtr = std::make_unique<CommandBar>("");
    commandBar_ = cmdPtr.get();
    addComponent(std::move(cmdPtr));
}

void RestaurantPanel::setMessage(const std::string& message) {
    if (commandBar_) {
        commandBar_->setMessage(message);
    }
}
