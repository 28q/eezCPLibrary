#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedXorCostBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedXorCostBudget.hpp.html
#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace eez::daily {
inline std::optional<std::uint64_t> shared_xor_cost_budget(std::span<const std::uint64_t> a,
                                                           std::uint64_t budget) {
    using U = std::uint64_t;
    std::array<U, 64> ones{};
    for (auto x : a)
        for (unsigned j = 0; j < 64; ++j)
            ones[j] += (x >> j) & 1U;
    auto charge = [&](unsigned j, bool bit, U avail) -> std::optional<U> {
        U n = bit ? a.size() - ones[j] : ones[j], w = U{1} << j;
        if (n > avail / w)
            return std::nullopt;
        return n * w;
    };
    std::array<U, 65> low{};
    for (unsigned j = 0; j < 64; ++j) {
        auto z = charge(j, ones[j] > a.size() - ones[j], budget - low[j]);
        if (!z)
            return std::nullopt;
        low[j + 1] = low[j] + *z;
    }
    U res = 0;
    for (unsigned j = 64; j--;) {
        auto x = charge(j, true, budget - low[j]);
        if (x) {
            res |= U{1} << j;
            budget -= *x;
        } else
            budget -= *charge(j, false, budget - low[j]);
    }
    return res;
}
} // namespace eez::daily
