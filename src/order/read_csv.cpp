#include <exchange_sim/order/order.hpp>
#include <exchange_sim/order/read_csv.hpp>

#include <charconv>
#include <expected>
#include <filesystem>
#include <fstream>
#include <generator>
#include <iostream>
#include <string>
#include <vector>

namespace {
const std::filesystem::path data_path =
    // src/lob/read_csv.cpp -> <project root>/data
    std::filesystem::path(__FILE__).parent_path().parent_path().parent_path() /
    "data";

std::vector<std::string> _split_line(const std::string &line) {
    std::vector<std::string> fields;
    std::size_t start = 0;

    while (true) {
        const auto comma = line.find(',', start);

        fields.push_back(line.substr(
            start, comma == std::string::npos ? comma : comma - start));

        if (comma == std::string::npos) {
            break;
        }

        start = comma + 1;
    }

    return fields;
}

std::generator<std::vector<std::string>> _read_csv_impl(std::ifstream file) {
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back(); // Handle CRLF line endings.
        }

        co_yield _split_line(line);
    }
}

std::expected<std::generator<std::vector<std::string>>, FileNotFound>
_read_csv(const std::string &lob_name, const std::string &order_type) {
    const auto file_name = order_type + ".csv";
    const std::filesystem::path path = data_path / lob_name / file_name;
    std::ifstream file(path);

    if (!file) {
        return std::unexpected{FileNotFound{path}};
    }

    return _read_csv_impl(std::move(file));
}

bool _parse_value(const std::string &text, auto &value) {
    const auto *begin = text.data();
    const auto *end = begin + text.size();
    const auto [ptf, ec] = std::from_chars(begin, end, value);
    return ec == std::errc{} && ptf == end;
};

bool _parse_buy_sell(const std::string &text, Side &value) {
    if (text == "Buy") {
        value = Side::Buy;
        return true;
    } else if (text == "Sell") {
        value = Side::Sell;
        return true;
    }
    return false;
}

std::expected<LimitOrder, ParseError>
_parse_limit_order(const std::vector<std::string> &fields,
                   std::size_t line_number) {
    const auto error = [line_number](std::string message) {
        return std::unexpected{ParseError{line_number, std::move(message)}};
    };

    if (fields.size() != 5) {
        return error("LimitOrder expected 5 fields");
    }

    LimitOrder order{};

    if (!_parse_value(fields[0], order.order_id)) {
        return error("Invalid order_id");
    }

    if (!_parse_value(fields[1], order.timestamp_ms)) {
        return error("Invalid timestamp_ms");
    }

    if (!_parse_buy_sell(fields[2], order.side)) {
        return error("Invalid side");
    }

    if (!_parse_value(fields[3], order.limit_price)) {
        return error("Invalid limit_price");
    }

    if (!_parse_value(fields[4], order.quantity)) {
        return error("Invalid quantity");
    }

    return order;
}

std::expected<MarketOrder, ParseError>
_parse_market_order(const std::vector<std::string> &fields,
                    std::size_t line_number) {
    const auto error = [line_number](std::string message) {
        return std::unexpected{ParseError{line_number, std::move(message)}};
    };

    if (fields.size() != 4) {
        return error("Market order expects 4 fields");
    }

    MarketOrder order{};

    if (!_parse_value(fields[0], order.order_id)) {
        return error("Invalid order_id");
    }

    if (!_parse_value(fields[1], order.timestamp_ms)) {
        return error("Invalid timestamp_ms");
    }

    if (!_parse_buy_sell(fields[2], order.side)) {
        return error("Invalid side");
    }

    if (!_parse_value(fields[3], order.quantity)) {
        return error("Invalid quantity");
    }

    return order;
}

} // namespace

ReadResult read_lo(const std::string &lob_name) {
    auto row_results = _read_csv(lob_name, "lo");
    if (!row_results) {
        return std::unexpected{ReadError{row_results.error()}};
    }

    Orders orders;
    std::size_t line_number = 0;

    for (const auto &fields : *row_results) {
        ++line_number;

        auto order = _parse_limit_order(fields, line_number);
        if (!order) {
            return std::unexpected{ReadError{std::move(order.error())}};
        }

        orders.emplace_back(*order);
    }

    return orders;
}

ReadResult read_mo(const std::string &lob_name) {
    auto row_results = _read_csv(lob_name, "mo");
    if (!row_results) {
        return std::unexpected{ReadError{row_results.error()}};
    }

    Orders orders;
    std::size_t line_number = 0;

    for (const auto &fields : *row_results) {
        ++line_number;

        auto order = _parse_market_order(fields, line_number);
        if (!order) {
            return std::unexpected{ReadError{std::move(order.error())}};
        }

        orders.emplace_back(*order);
    }

    return orders;
}

Orders read_lob(const std::string &lob_name) {
    Orders orders;

    auto limit_orders = read_lo(lob_name);
    if (limit_orders) {
        for (const auto &order : *limit_orders) {
            orders.emplace_back(order);
        }
    }

    return orders;
}
