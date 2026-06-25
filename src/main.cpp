#include "order_book.hpp"
#include <iostream>

int main() {
    using namespace engine;

    OrderBook book;

    book.addOrder(Order(1, Side::Buy, 10050, 100));   // buy 100 @ 100.50
    book.addOrder(Order(2, Side::Sell, 10100, 50));    // sell 50 @ 101.00

    Price bid, ask;
    if (book.bestBid(bid)) {
        std::cout << "Best bid: " << bid << "\n";
    }
    if (book.bestAsk(ask)) {
        std::cout << "Best ask: " << ask << "\n";
    }

    std::cout << "Resting bids: " << book.bidCount() << "\n";
    std::cout << "Resting asks: " << book.askCount() << "\n";

    return 0;
}
