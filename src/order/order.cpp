#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/order.hpp>
#include <exchange_sim/order/read_csv.hpp>

#include <print>

void print_orders(const Orders orders) {
    for (const auto &order : orders) {
        std::visit(
            overloaded{
                [](const LimitOrder &o) {
                    std::println("{},{},{},{},{}", o.order_id, o.timestamp_ms,
                                 o.side == Side::Buy ? "Buy" : "Sell",
                                 o.limit_price, o.quantity);
                },
                [](const MarketOrder &o) {
                    std::println("{},{},{},{}", o.order_id, o.timestamp_ms,
                                 o.side == Side::Buy ? "Buy" : "Sell",
                                 o.quantity);
                },
            },
            order);
    }
}

void print_execution_orders(const ExecutionOrders execution_orders) {
    for (const auto &o : execution_orders) {
        std::println("{},{},{},{},{}", o.order_id, o.timestamp_ms,
                     o.side == Side::Buy ? "Buy" : "Sell", o.price, o.quantity);
    }
}
