#include "order_book.hpp"

namespace engine {

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;

    // NOTE: This is a placeholder implementation. It currently just rests
    // every order on the book without checking whether it crosses the
    // opposite side. This is intentional - matching logic is your
    // week 3-4 task. For now this lets the project compile and lets you
    // test that orders are stored and retrievable correctly.

    if (order.side == Side::Buy) {
        bids_[order.price].push_back(order);
    } else {
        asks_[order.price].push_back(order);
    }

    return trades;
}

bool OrderBook::cancelOrder(OrderId id) {
    for (auto& [price, orders] : bids_) {
        for (auto it = orders.begin(); it != orders.end(); ++it) {
            if (it->id == id) {
                orders.erase(it);
                return true;
            }
        }
    }
    for (auto& [price, orders] : asks_) {
        for (auto it = orders.begin(); it != orders.end(); ++it) {
            if (it->id == id) {
                orders.erase(it);
                return true;
            }
        }
    }
    return false;
}

bool OrderBook::bestBid(Price& out) const {
    if (bids_.empty()) return false;
    out = bids_.begin()->first;
    return true;
}

bool OrderBook::bestAsk(Price& out) const {
    if (asks_.empty()) return false;
    out = asks_.begin()->first;
    return true;
}

size_t OrderBook::bidCount() const {
    size_t count = 0;
    for (const auto& [price, orders] : bids_) count += orders.size();
    return count;
}

size_t OrderBook::askCount() const {
    size_t count = 0;
    for (const auto& [price, orders] : asks_) count += orders.size();
    return count;
}

} // namespace engine
