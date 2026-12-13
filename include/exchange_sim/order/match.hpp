#pragma once

#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/market_order.hpp>
#include <exchange_sim/order/order.hpp>

ExecutionOrders match_market_order(Orders &orders, MarketOrder order);
