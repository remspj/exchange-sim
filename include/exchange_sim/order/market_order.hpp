#pragma once

#include <cstdint>
#include <format>

#include <exchange_sim/order/_side.hpp>

struct MarketOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    Side side;
    std::uint64_t quantity;

    std::string MarketOrder::to_string() const {
        return std::format(
            "MarketOrder(id={} timestamp={} side={} limit_price={} qty={})",
            order_id, timestamp_ms, side, quantity);
    }
};
