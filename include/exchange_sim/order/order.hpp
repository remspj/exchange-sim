#pragma once

#include <exchange_sim/order/limit_order.hpp>
#include <exchange_sim/order/market_order.hpp>

#include <variant>
#include <vector>

using Order = std::variant<LimitOrder, MarketOrder>;
using Orders = std::vector<Order>;

void print_orders(const Orders orders);
