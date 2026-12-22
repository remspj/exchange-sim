#pragma once

#include <exchange_sim/order/execution_order.hpp>
#include <exchange_sim/order/market_order.hpp>
#include <exchange_sim/order/order_book.hpp>

ExecutionOrders match_order(OrderBook book, Order order);
