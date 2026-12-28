#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededTwoKindCloning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededTwoKindCloning.hpp.html
#include <cstdint>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t, std::uint64_t>> seeded_two_kind_cloning(std::uint64_t a,
                                                                                      std::uint64_t b) {
    if (!a)
        return std::nullopt;
    auto x = a - 1;
    if (b < x || ((b - x) & 1) || (!x && b))
        return std::nullopt;
    return std::pair{x, (b - x) / 2};
}
} // namespace eez::daily
