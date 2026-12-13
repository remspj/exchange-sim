#pragma once

#include <exchange_sim/order/order.hpp>

#include <expected>
#include <filesystem>
#include <format>
#include <string>
#include <variant>

// Bundles several lambdas into one callable, for use with std::visit.
template <class... Fs> struct overloaded : Fs... {
    using Fs::operator()...;
};

struct ParseError {
    std::size_t line;
    std::string message;
};

struct FileNotFound {
    std::filesystem::path path;
};

using ReadError = std::variant<ParseError, FileNotFound>;
using ReadResult = std::expected<Orders, ReadError>;

inline std::string to_string(const ReadError &err) {
    return std::visit(overloaded{
                          [](const FileNotFound &e) {
                              return std::format("File not found: {}",
                                                 e.path.string());
                          },
                          [](const ParseError &e) {
                              return std::format("Parse error on line {}: {}",
                                                 e.line, e.message);
                          },
                      },
                      err);
}

ReadResult read_lo(const std::string &lob_name);
ReadResult read_mo(const std::string &lob_name);
Orders read_lob(const std::string &lob_name);
void print_orders(const Orders);
