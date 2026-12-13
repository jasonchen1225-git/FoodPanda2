#pragma once
#include "Panel/Panel.h"
#include "Restaurant/RestaurantData.h"

class StatusBar : public Renderable {
public:
    explicit StatusBar(const RestaurantData& data);
    void render(std::ostream& out) const override;

private:
    const RestaurantData& data_;
};
