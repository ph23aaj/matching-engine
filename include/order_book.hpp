#pragma once

#include "order.hpp"
#include <map>
#include <list>
#include <vector>

namespace engine {

// Represents a completed trade between two orders.
struct Trade {
    OrderId buyOrderId;
    OrderId sellOrderId;
    Price price;
    Quantity quantity;
};

class OrderBook {
public:
    // Adds a new order to the book. If it crosses the spread (i.e. a buy
    // order's price >= best ask, or a sell order's price <= best bid),
    // it should match immediately against resting orders before resting
    // itself. Returns any trades generated.
    std::vector<Trade> addOrder(Order order);

    // Removes a resting order by id. Returns true if found and removed.
    bool cancelOrder(OrderId id);

    // Best bid / ask price, for inspection and testing.
    // Returns true and sets `out` if a bid/ask exists, false otherwise.
    bool bestBid(Price& out) const;
    bool bestAsk(Price& out) const;

    size_t bidCount() const;
    size_t askCount() const;

private:
    // Bids: highest price should match first -> sorted descending.
    // std::map sorts ascending by default, so we use std::greater<Price>.
    std::map<Price, std::list<Order>, std::greater<Price>> bids_;

    // Asks: lowest price should match first -> sorted ascending (default).
    std::map<Price, std::list<Order>> asks_;

    // TODO (week 3-4): implement the actual matching logic here.
    // Roughly: when a new order comes in, check the opposite side's best
    // price level. If the new order crosses it, match against the front
    // of that price level's list (price-time priority: earliest order at
    // that price goes first). Partially fill if quantities don't match
    // exactly. Keep matching against subsequent price levels until the
    // incoming order is fully filled or no longer crosses the book.
    // Whatever quantity remains unfilled gets added to the book as a
    // resting order.
};

} // namespace engine
