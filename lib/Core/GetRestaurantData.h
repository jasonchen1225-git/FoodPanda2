#pragma once
#include "Restaurant/Restaurant.h"
#include <string>
#include <vector>

std::vector<Restaurant> getRestaurantData(const std::string& path = "data/restaurants.csv");
