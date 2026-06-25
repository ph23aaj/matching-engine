#include "order.hpp"

namespace engine {

Order::Order(OrderId id_, Side side_, Price price_, Quantity quantity_)
    : id(id_),
      side(side_),
      price(price_),
      quantity(quantity_),
      timestamp(std::chrono::steady_clock::now()) {}

} // namespace engine
