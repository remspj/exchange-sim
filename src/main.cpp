#include <vector>

#include <exchange_sim/order/limit_order.hpp>
#include <exchange_sim/order/market_order.hpp>
#include <exchange_sim/order/match.hpp>
#include <exchange_sim/order/order_book.hpp>

int main() {
    // match market order
    auto sell_limit_orders = {
        SellLimitOrder{
            .order_id = 1000000005,
            .timestamp_ms = 1782303011006,
            .limit_price = 100,
            .quantity = 1,
        },
    };

    auto book = OrderBook{.buy_market_orders = {},
                          .buy_limit_orders = {},
                          .sell_market_orders = {},
                          .sell_limit_orders = sell_limit_orders};

    // auto execution_orders = match_limit_order(book, order);
    // print_execution_orders(execution_orders);
    // print_order_book(book);
}
