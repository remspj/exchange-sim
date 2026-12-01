#pragma once

#include <cstdint>
#include <variant>
#include <vector>

enum class Side { Buy, Sell };

struct LimitOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    Side side;
    double limit_price;
    std::uint64_t quantity;
};

struct MarketOrder {
    std::uint64_t order_id;
    std::uint64_t timestamp_ms; // unix ms
    Side side;
    std::uint64_t quantity;
};

using Order = std::variant<LimitOrder, MarketOrder>;
using Orders = std::vector<Order>;
