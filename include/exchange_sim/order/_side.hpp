#pragma once

#include <format>
#include <string_view>

enum class Side { Buy, Sell };

template <> struct std::formatter<Side> : std::formatter<std::string_view> {
    auto format(Side s, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(
            s == Side::Buy ? "Buy" : "Sell", ctx);
    }
};
