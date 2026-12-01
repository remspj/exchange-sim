#include <exchange_sim/lob/read_csv.hpp>
#include <print>

int main() {
    auto result = read_lo("lob-1");

    if (!result) {
        std::println(stderr, "{}", to_string(result.error()));
        return 1;
    }

    for (const auto &order : *result) {
        std::visit(
            overloaded{
                [](const LimitOrder &o) {
                    std::println("{},{},{},{},{}", o.order_id, o.timestamp_ms,
                                 o.side == Side::Buy ? "Buy" : "Sell",
                                 o.limit_price, o.quantity);
                },
                [](const MarketOrder &o) {
                    std::println("{},{},{},{}", o.order_id, o.timestamp_ms,
                                 o.side == Side::Buy ? "Buy" : "Sell",
                                 o.quantity);
                },
            },
            order);
    }
}
