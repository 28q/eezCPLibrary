#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurplusColorBarter.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SurplusColorBarter.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_color_barter_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_color_barter_detail
inline std::optional<std::uint64_t> minimum_color_barter(std::span<const std::uint32_t> stock,
                                                         std::span<const std::uint32_t> need,
                                                         std::uint32_t h) {
    using namespace minimum_color_barter_detail;

    check(stock.size());
    check(need.size());
    if (stock.size() != need.size() || !h)
        return std::nullopt;
    U have = 0, want = 0;
    for (std::size_t i = 0; i < stock.size(); ++i)
        if (stock[i] >= need[i])
            have += (stock[i] - need[i]) / h;
        else
            want += need[i] - stock[i];
    if (want > have)
        return std::nullopt;
    return want;
}
} // namespace eez::daily
