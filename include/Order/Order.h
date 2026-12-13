#pragma once
#include <vector>

struct OrderLine {
    int itemId = 0;
    int quantity = 0;
};

class Order {
public:
    void addItem(int itemId, int quantity);
    void removeItem(int itemId);
    void clear();
    bool empty() const { return lines_.empty(); }
    const std::vector<OrderLine>& lines() const { return lines_; }

private:
    std::vector<OrderLine> lines_;
};
