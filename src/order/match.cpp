#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/order.hpp>

namespace {
ExecutionOrders _match_market_order_buy(Orders &orders, MarketOrder order) {
    ExecutionOrders fills;

    // MarketOrder order = {.order_id = 1000000005,
    //                      .timestamp_ms = 1782303011006,
    //                      .side = Side::Buy,
    //                      .quantity = 1};

    float remaining = order.quantity;
    for (auto _order : orders) {
    }

    return fills;
}

ExecutionOrders _match_market_order_sell(Orders &orders, MarketOrder order) {

    return ExecutionOrders{};
}
} // namespace

ExecutionOrders match_market_order(Orders &orders, MarketOrder order) {
    if (order.quantity == 0) {
        return ExecutionOrders{};
    }

    if (order.side == Side::Buy) {
        return _match_market_order_buy(orders, order);
    } else {
        return _match_market_order_sell(orders, order);
    }
};
