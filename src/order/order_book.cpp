#include <print>

#include <exchange_sim/order/order_book.hpp>

void print_order_book(const OrderBook book) {
    std::println("Buys {}, Sells {}", book.buys.size(), book.sells.size());
}
