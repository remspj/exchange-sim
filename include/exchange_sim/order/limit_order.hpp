#pragma once

#include <cstdint>

#include <exchange_sim/order/_concept.hpp>
#include <exchange_sim/order/_side.hpp>

#include <format>
#include <string>

struct LimitOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    Side side;
    double limit_price;
    std::uint64_t quantity;

    std::string LimitOrder::to_string() const {
        return std::format(
            "LimitOrder(id={} timestamp={} side={} limit_price={} qty={})",
            order_id, timestamp_ms, side, limit_price, quantity);
    }
};
