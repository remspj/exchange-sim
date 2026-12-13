#include <exchange_sim/order/match.hpp>
#include <exchange_sim/order/order.hpp>
#include <exchange_sim/order/read_csv.hpp>

int main() {
    // load OB
    auto lob = read_lob("lob-1");
    print_orders(lob);

    // match market order
    MarketOrder order = {.order_id = 1000000005,
                         .timestamp_ms = 1782303011006,
                         .side = Side::Buy,
                         .quantity = 1};

    auto execution_orders = match_market_order(lob, order);
    print_execution_orders(execution_orders);
}
