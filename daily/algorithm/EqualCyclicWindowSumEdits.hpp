#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualCyclicWindowSumEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualCyclicWindowSumEdits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EqualCyclicWindows {
    std::uint64_t unit_edits;
    std::vector<int> result;
};
// Make sums of all cyclic windows of the specified positive length equal using unit point edits.
inline std::optional<EqualCyclicWindows> equal_cyclic_window_sum_edits(std::span<const int> p,
                                                                       std::size_t k) {
    if (!k || k > p.size())
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("cyclic length");
    const auto g = std::gcd(p.size(), k);
    EqualCyclicWindows out{0, {p.begin(), p.end()}};
    std::vector<int> values;
    for (std::size_t r = 0; r < g; ++r) {
        values.clear();
        for (auto i = r; i < p.size(); i += g)
            values.push_back(p[i]);
        std::sort(values.begin(), values.end());
        const int m = values[values.size() / 2];
        for (auto i = r; i < p.size(); i += g) {
            out.result[i] = m;
            const auto d = std::int64_t(p[i]) - m;
            out.unit_edits += std::uint64_t(d < 0 ? -d : d);
        }
    }
    return out;
}
} // namespace eez::daily
