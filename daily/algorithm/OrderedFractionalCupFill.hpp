#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedFractionalCupFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedFractionalCupFill.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::uint32_t>>
ordered_fractional_cup_fill(std::span<const std::uint32_t> cap, std::uint64_t total, std::uint32_t p = 1,
                            std::uint32_t q = 2) {
    using U = std::uint64_t;
    if (!q || p > q)
        throw std::invalid_argument("fill fraction");
    if (cap.size() > 1000000)
        throw std::length_error("cups");
    std::vector<std::uint32_t> z(cap.size());
    std::vector<std::size_t> ids(cap.size());
    U amount = 0, space = 0;
    for (std::size_t i = 0; i < cap.size(); ++i) {
        auto prod = U(cap[i]) * p;
        z[i] = static_cast<std::uint32_t>(prod / q + (prod % q != 0));
        amount += z[i];
        space += cap[i];
        ids[i] = i;
    }
    if (total < amount || total > space)
        return std::nullopt;
    std::sort(ids.begin(), ids.end(), [&](auto i, auto j) { return cap[i] > cap[j]; });
    auto left = total - amount;
    for (auto i : ids) {
        auto x = std::min<U>(left, cap[i] - z[i]);
        z[i] += static_cast<std::uint32_t>(x);
        left -= x;
    }
    return z;
}
} // namespace eez::daily
