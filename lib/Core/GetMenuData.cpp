#include "GetMenuData.h"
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
    int value = 0;
    try {
        value = std::stoi(field, &idx);
    } catch (const std::exception&) {
        throw std::runtime_error("Invalid integer field: " + field);
    }
    if (idx != field.size()) {
        throw std::runtime_error("Trailing characters in integer field: " + field);
    }
    return value;
}

std::string trim(const std::string& value) {
    std::size_t start = value.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return "";
    }
    std::size_t end = value.find_last_not_of(" \t");
    return value.substr(start, end - start + 1);
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current.push_back(c);
            }
        } else if (c == '"') {
            inQuotes = true;
        } else if (c == ',') {
            fields.push_back(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }

    if (inQuotes) {
        throw std::runtime_error("Unterminated quoted field");
    }
    fields.push_back(current);
    return fields;
}

std::vector<std::string> splitAllergens(const std::string& field) {
    std::vector<std::string> result;
    std::size_t start = 0;
    while (start <= field.size()) {
        std::size_t pos = field.find(';', start);
        std::string token = (pos == std::string::npos)
                                ? field.substr(start)
                                : field.substr(start, pos - start);
        token = trim(token);
        if (!token.empty()) {
            result.push_back(token);
        }
        if (pos == std::string::npos) {
            break;
        }
        start = pos + 1;
    }
    return result;
}
} // namespace

std::vector<MenuItem> getMenuData(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<MenuItem> result;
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

        std::vector<std::string> fields = splitCsvLine(line);
        if (fields.size() != 6) {
            throw std::runtime_error("Expected 6 menu fields");
        }

        MenuItem item;
        item.id = parseStrictInt(trim(fields[0]));
        item.name = trim(fields[1]);
        item.price = parseStrictInt(trim(fields[2]));

        int vegetarianFlag = parseStrictInt(trim(fields[3]));
        if (vegetarianFlag != 0 && vegetarianFlag != 1) {
            throw std::runtime_error("Vegetarian flag must be 0 or 1");
        }
        item.vegetarian = vegetarianFlag == 1;
        item.spicyLevel = parseStrictInt(trim(fields[4]));
        item.allergens = splitAllergens(fields[5]);

        if (item.name.empty()) {
            throw std::runtime_error("Menu item name is empty");
        }
        result.push_back(item);
    }

    return result;
}
