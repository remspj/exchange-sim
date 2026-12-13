#pragma once

#include <concepts>
#include <string>

template <class T>
concept Stringifiable = requires(const T &value) {
    { value.to_string() } -> std::same_as<std::string>;
};
