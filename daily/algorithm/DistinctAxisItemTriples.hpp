#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAxisItemTriples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAxisItemTriples.hpp.html
#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::uint64_t distinct_axis_item_triples(std::span<const std::pair<int, int>> a) {
    using U = std::uint64_t;
    U n = a.size();
    if (n > 1000000)
        throw std::length_error("items");
    std::map<int, U> x, y;
    std::set<std::pair<int, int>> seen;
    for (auto i : a) {
        if (!seen.insert(i).second)
            throw std::invalid_argument("duplicate pair");
        ++x[i.first];
        ++y[i.second];
    }
    U ans = n < 3 ? 0 : n * (n - 1) * (n - 2) / 6;
    for (auto [i, j] : a)
        ans -= (x[i] - 1) * (y[j] - 1);
    return ans;
}
} // namespace eez::daily
