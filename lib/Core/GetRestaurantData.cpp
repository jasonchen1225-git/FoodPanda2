#include "GetRestaurantData.h"
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int parseStrictInt(const std::string& field) {
    if (field.empty()) {
        throw std::runtime_error("Empty integer field");
    }
    std::size_t idx = 0;
    int val = 0;
    try {
        val = std::stoi(field, &idx);
    } catch (const std::exception&) {
        throw std::runtime_error("Invalid integer field: " + field);
    }
    if (idx != field.size()) {
        throw std::runtime_error("Trailing characters in integer field: " + field);
    }
    return val;
}
} // namespace

std::vector<Restaurant> getRestaurantData(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<Restaurant> result;
    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (firstLine) {
            firstLine = false;
            continue;
        }
        if (line.empty()) {
            continue;
        }

        std::size_t firstComma = line.find(',');
        if (firstComma == std::string::npos) {
            throw std::runtime_error("Fewer than four fields");
        }
        std::size_t lastComma = line.rfind(',');
        if (lastComma == firstComma) {
            throw std::runtime_error("Fewer than four fields");
        }
        std::size_t secondLastComma = line.rfind(',', lastComma - 1);
        if (secondLastComma == firstComma || secondLastComma == std::string::npos) {
            throw std::runtime_error("Fewer than four fields");
        }

        std::string idStr = line.substr(0, firstComma);
        std::string nameStr = line.substr(firstComma + 1, secondLastComma - firstComma - 1);
        std::string feeStr = line.substr(secondLastComma + 1, lastComma - secondLastComma - 1);
        std::string ratingStr = line.substr(lastComma + 1);

        if (nameStr.size() >= 2 && nameStr.front() == '"' && nameStr.back() == '"') {
            nameStr = nameStr.substr(1, nameStr.size() - 2);
        }

        Restaurant r;
        r.id = parseStrictInt(idStr);
        r.name = nameStr;
        r.deliveryFee = parseStrictInt(feeStr);
        r.rating = parseStrictInt(ratingStr);
        result.push_back(r);
    }

    return result;
}
