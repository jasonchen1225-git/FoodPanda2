#include "DeliveryApp.h"
#include "GetRestaurantData.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    try {
        auto restaurants = getRestaurantData("data/restaurants.csv");
        DeliveryApp app(restaurants, 5);

        std::string line;
        while (true) {
            app.render(std::cout);
            if (!std::getline(std::cin, line)) {
                break;
            }

            std::istringstream iss(line);
            std::string cmd;
            if (!(iss >> cmd)) {
                app.setMessage("Empty command.");
                continue;
            }

            if (cmd == "q") {
                break;
            } else if (cmd == "n") {
                app.table().nextPage();
                app.setMessage("Next page.");
            } else if (cmd == "p") {
                app.table().prevPage();
                app.setMessage("Previous page.");
            } else if (cmd == "clear") {
                app.data().clearFilters();
                app.table().firstPage();
                app.setMessage("Filters cleared.");
            } else if (cmd == "fee") {
                int fee = 0;
                std::string extra;
                if (!(iss >> fee) || (iss >> extra)) {
                    app.setMessage("Usage: fee N");
                    continue;
                }
                try {
                    app.data().setMaxDeliveryFee(fee);
                    app.table().firstPage();
                    app.setMessage("Max fee updated.");
                } catch (const std::exception& e) {
                    app.setMessage(std::string("Error: ") + e.what());
                }
            } else if (cmd == "rating") {
                int rating = 0;
                std::string extra;
                if (!(iss >> rating) || (iss >> extra)) {
                    app.setMessage("Usage: rating N");
                    continue;
                }
                try {
                    app.data().setMinRating(rating);
                    app.table().firstPage();
                    app.setMessage("Min rating updated.");
                } catch (const std::exception& e) {
                    app.setMessage(std::string("Error: ") + e.what());
                }
            } else if (cmd == "sort") {
                std::string mode;
                std::string extra;
                if (!(iss >> mode) || (iss >> extra)) {
                    app.setMessage("Usage: sort id/fee/rating");
                    continue;
                }
                if (mode == "id") {
                    app.data().setSortMode(SortMode::IdAscending);
                    app.table().firstPage();
                    app.setMessage("Sorted by ID.");
                } else if (mode == "fee") {
                    app.data().setSortMode(SortMode::DeliveryFeeAscending);
                    app.table().firstPage();
                    app.setMessage("Sorted by fee.");
                } else if (mode == "rating") {
                    app.data().setSortMode(SortMode::RatingDescending);
                    app.table().firstPage();
                    app.setMessage("Sorted by rating.");
                } else {
                    app.setMessage("Unknown sort mode.");
                }
            } else if (cmd == "update") {
                int id = 0, fee = 0, rating = 0;
                std::string extra;
                if (!(iss >> id >> fee >> rating) || (iss >> extra)) {
                    app.setMessage("Usage: update ID FEE RATING");
                    continue;
                }
                try {
                    if (app.data().updateRestaurant(id, fee, rating)) {
                        app.table().firstPage();
                        app.setMessage("Restaurant updated.");
                    } else {
                        app.setMessage("Restaurant ID not found.");
                    }
                } catch (const std::exception& e) {
                    app.setMessage(std::string("Error: ") + e.what());
                }
            } else {
                app.setMessage("Unknown command.");
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
