#pragma once

#include <cstdint>
#include <vector>

#include <exchange_sim/order/_side.hpp>

struct ExecutionOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    Side side;
    double price;
    std::uint64_t quantity;
};

using ExecutionOrders = std::vector<ExecutionOrder>;

void print_execution_orders(const ExecutionOrders execution_orders);
