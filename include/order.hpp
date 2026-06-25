#pragma once

#include <cstdint>
#include <chrono>

namespace engine {

enum class Side {
    Buy,
    Sell
};

// Using integer cents/ticks for price rather than floating point.
// Floating point price comparisons are a classic source of bugs in
// trading systems - 0.1 + 0.2 != 0.3 in float arithmetic. Real exchanges
// represent price as integers (smallest tick size) for exactly this reason.
using Price = int64_t;
using Quantity = int64_t;
using OrderId = uint64_t;

struct Order {
    OrderId id;
    Side side;
    Price price;
    Quantity quantity;
    std::chrono::steady_clock::time_point timestamp;

    Order(OrderId id_, Side side_, Price price_, Quantity quantity_);
};

} // namespace engine
