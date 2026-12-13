#pragma once
#include "Panel/Panel.h"
#include "Restaurant/Restaurant.h"
#include "Restaurant/RestaurantData.h"
#include <vector>

class TableHeader : public Renderable {
public:
    void render(std::ostream& out) const override;
};

class RestaurantRow : public Renderable {
public:
    explicit RestaurantRow(Restaurant restaurant);
    void render(std::ostream& out) const override;

private:
    Restaurant restaurant_;
};

class RestaurantList : public Renderable {
public:
    RestaurantList(const RestaurantData& data, int pageSize = 5);

    int getTotalPages() const;
    int getCurrentPage() const;
    void nextPage();
    void prevPage();
    void firstPage();
    std::vector<Restaurant> getCurrentItems() const;

    void render(std::ostream& out) const override;

private:
    const RestaurantData& data_;
    int pageSize_;
    int currentPage_ = 1;
};
