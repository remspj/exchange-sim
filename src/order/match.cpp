#include <variant>

#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/limit_order.hpp>
#include <exchange_sim/order/market_order.hpp>
#include <exchange_sim/order/order_book.hpp>

namespace {
template <class... Handlers> struct overloaded : Handlers... {
    using Handlers::operator()...;
};

ExecutionOrders match_buy_market_order(OrderBook book, BuyMarketOrder order) {
    ExecutionOrders fills;

    for (int i = 0; i < book.sell_market_orders.size(); i++) {
    }

    for (int i = 0; i < book.sell_limit_orders.size(); i++) {
    }

    // add remainder to book
    if (order.quantity != 0) {
        for (int i = 0; i < book.buy_market_orders.size(); i++) {
        }
    }

    return fills;
}

ExecutionOrders match_sell_market_order(OrderBook book, SellMarketOrder order) {
    ExecutionOrders fills;
    return fills;
}

ExecutionOrders match_buy_limit_order(OrderBook book, BuyLimitOrder order) {
    ExecutionOrders fills;
    return fills;
}

ExecutionOrders match_sell_limit_order(OrderBook book, SellLimitOrder order) {
    ExecutionOrders fills;
    return fills;
}
} // namespace

ExecutionOrders match_order(OrderBook book, Order order) {
    return std::visit(overloaded{
                          [&book](const BuyMarketOrder &buy) {
                              return match_buy_market_order(book, buy);
                          },
                          [&book](const BuyLimitOrder &buy) {
                              return match_buy_limit_order(book, buy);
                          },
                          [&book](const SellMarketOrder &sell) {
                              return match_sell_market_order(book, sell);
                          },
                          [&book](const SellLimitOrder &sell) {
                              return match_sell_limit_order(book, sell);
                          },
                      },
                      order);
};
