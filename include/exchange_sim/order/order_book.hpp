#pragma once

#include <variant>

#include <exchange_sim/order/limit_order.hpp>
#include <exchange_sim/order/market_order.hpp>

struct OrderBook {
    BuyMarketOrders buy_market_orders;
    BuyLimitOrders buy_limit_orders;

    SellMarketOrders sell_market_orders;
    SellLimitOrders sell_limit_orders;

    std::string to_string() const {
        return std::format("OrderBook(BuyMarketOrders={}, BuyLimitOrders={}, "
                           "SellMarketOrders={}, SellLimitOrders={})",
                           buy_market_orders.size(), buy_limit_orders.size(),
                           sell_market_orders.size(), sell_limit_orders.size());
    }
};

using Order = std::variant<BuyMarketOrder, BuyLimitOrder, SellMarketOrder,
                           SellLimitOrder>;
