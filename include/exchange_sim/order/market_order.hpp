#pragma once

#include <cstdint>
#include <format>
#include <string>
#include <vector>

#include <exchange_sim/order/_concept.hpp>

struct BuyMarketOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format("BuyMarketOrder(id={} timestamp={} qty={})",
                           order_id, timestamp_ms, quantity);
    }
};

using BuyMarketOrders = std::vector<BuyMarketOrder>;

struct SellMarketOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    std::uint64_t quantity;

    std::string to_string() const {
        return std::format("SellMarketOrder(id={} timestamp={} qty={})",
                           order_id, timestamp_ms, quantity);
    }
};

using SellMarketOrders = std::vector<SellMarketOrder>;
