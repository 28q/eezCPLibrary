#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<bool> maximum_divisibility_antichain_members(unsigned m,
                                                                std::span<const std::uint32_t> a) {
    if (!m || m > 1000000)
        throw std::out_of_range("1 <= M <= 1e6");
    int end = int(2 * m);
    std::vector<std::uint32_t> mask(end + 1);
    for (auto x : a) {
        if (!x || x > static_cast<unsigned>(end))
            throw std::out_of_range("member");
        unsigned e = std::countr_zero(x), u = x >> e, b = 1u << e;
        if (mask[u] & b)
            throw std::invalid_argument("distinct values");
        mask[u] |= b;
    }
    std::vector<bool> out(a.size());
    std::vector<int> lo(end + 1), hi(end + 1, 30);
    for (int u = end - 1; u >= 1; u -= 2) {
        int floor = 0;
        for (int v = 3 * u; v <= end; v += 2 * u)
            floor = std::max(floor, lo[v] + 1);
        auto allowed = mask[u] >> floor;
        if (!allowed)
            return out;
        lo[u] = floor + std::countr_zero(allowed);
    }
    for (int u = 1; u < end; u += 2) {
        if (hi[u] < 0)
            return out;
        auto allowed = mask[u] & ((1u << (hi[u] + 1)) - 1);
        if (!allowed)
            return out;
        hi[u] = int(std::bit_width(allowed)) - 1;
        for (int v = 3 * u; v <= end; v += 2 * u)
            hi[v] = std::min(hi[v], hi[u] - 1);
    }
    for (std::size_t i = 0; i < a.size(); ++i) {
        int e = std::countr_zero(a[i]);
        auto u = a[i] >> e;
        out[i] = lo[u] <= e && e <= hi[u];
    }
    return out;
}
} // namespace eez::daily
