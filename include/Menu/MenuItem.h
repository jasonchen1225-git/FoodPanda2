#pragma once
#include <string>
#include <vector>

struct MenuItem {
    int id = 0;
    std::string name;
    int price = 0;
    bool vegetarian = false;
    int spicyLevel = 0;
    std::vector<std::string> allergens;
};
