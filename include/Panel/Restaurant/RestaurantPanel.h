#pragma once
#include "Panel/Panel.h"
#include "Panel/Component/CommandBar.h"
#include "Panel/Restaurant/RestaurantList.h"
#include "Restaurant/RestaurantData.h"
#include <string>

class RestaurantPanel : public Panel {
public:
    RestaurantPanel(const RestaurantData& data, int pageSize = 5);

    RestaurantList& table() { return *table_; }
    const RestaurantList& table() const { return *table_; }
    void setMessage(const std::string& message);

private:
    RestaurantList* table_ = nullptr;
    CommandBar* commandBar_ = nullptr;
};
