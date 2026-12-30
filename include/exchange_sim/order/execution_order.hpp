#pragma once

#include <cstdint>
#include <format>
#include <string>
#include <variant>
#include <vector>

#include <exchange_sim/order/_concept.hpp>

struct BuyExecutionOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    double price;
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format(
            "BuyExecutionOrder(id={} timestamp={} price={} qty={})", order_id,
            timestamp_ms, price, quantity);
    }
};

using BuyExecutionOrders = std::vector<BuyExecutionOrder>;

struct SellExecutionOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    double price;
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format(
            "SellExecutionOrder(id={} timestamp={} price={} qty={})", order_id,
            timestamp_ms, price, quantity);
    }
};

using SellExecutionOrders = std::vector<BuyExecutionOrder>;

using ExecutionOrder = std::variant<BuyExecutionOrder, SellExecutionOrders>;
using ExecutionOrders = std::vector<ExecutionOrder>;
