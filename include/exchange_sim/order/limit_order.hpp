#pragma once

#include <cstdint>
#include <format>
#include <string>
#include <vector>

#include <exchange_sim/order/_concept.hpp>

struct BuyLimitOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    double limit_price;
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format(
            "BuyLimitOrder(id={} timestamp={} limit_price={} qty={})", order_id,
            timestamp_ms, limit_price, quantity);
    }
};

using BuyLimitOrders = std::vector<BuyLimitOrder>;

struct SellLimitOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    double limit_price;
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format(
            "SellLimitOrder(id={} timestamp={} limit_price={} qty={})",
            order_id, timestamp_ms, limit_price, quantity);
    }
};

using SellLimitOrders = std::vector<SellLimitOrder>;
