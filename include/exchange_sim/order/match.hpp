#pragma once

#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/market_order.hpp>
#include <exchange_sim/order/order.hpp>
#include <exchange_sim/order/order_book.hpp>

ExecutionOrders match_limit_order(OrderBook book, MarketOrder order);
ExecutionOrders match_market_order(OrderBook book, MarketOrder order);
