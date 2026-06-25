#include <catch2/catch_test_macros.hpp>
#include "order_book.hpp"

using namespace engine;

TEST_CASE("Order book starts empty", "[order_book]") {
    OrderBook book;
    Price out;
    REQUIRE(book.bestBid(out) == false);
    REQUIRE(book.bestAsk(out) == false);
    REQUIRE(book.bidCount() == 0);
    REQUIRE(book.askCount() == 0);
}

TEST_CASE("Single resting buy order shows up as best bid", "[order_book]") {
    OrderBook book;
    book.addOrder(Order(1, Side::Buy, 10050, 100));

    Price bid;
    REQUIRE(book.bestBid(bid) == true);
    REQUIRE(bid == 10050);
    REQUIRE(book.bidCount() == 1);
}

TEST_CASE("Cancel removes a resting order", "[order_book]") {
    OrderBook book;
    book.addOrder(Order(1, Side::Buy, 10050, 100));
    REQUIRE(book.cancelOrder(1) == true);
    REQUIRE(book.bidCount() == 0);
}

// TODO (week 3-4): once matching logic is implemented, add tests like:
// - "Crossing buy order matches resting sell order, generates a trade"
// - "Partial fill leaves remaining quantity resting on the book"
// - "Orders at the same price match in time priority order"
