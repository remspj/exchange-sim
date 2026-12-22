#pragma once

#include <exchange_sim/order/order.hpp>

struct OrderBook {
    Orders buys;
    Orders sells;
};

void print_order_book(const OrderBook book);
