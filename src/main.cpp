#include <exchange_sim/order/match.hpp>
#include <exchange_sim/order/order_book.hpp>
#include <exchange_sim/order/read_csv.hpp>

int main() {
    // match market order
    BuyMarketOrder order = {
        .order_id = 1000000005, .timestamp_ms = 1782303011006, .quantity = 1};

    auto book = OrderBook{buys = buys, sells = sells};

    auto execution_orders = match_limit_order(book, order);
    print_execution_orders(execution_orders);
    print_order_book(book);
}
