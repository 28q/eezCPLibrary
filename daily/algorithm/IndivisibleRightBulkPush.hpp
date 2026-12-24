#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleRightBulkPush.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleRightBulkPush.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BulkSweep {
    std::size_t first, destination;
}; // Execute i -> i+1 for first<=i<destination.
struct RightBulkPushPlan {
    std::uint64_t moves;
    std::vector<BulkSweep> sweeps;
};
// Move ALL contents of one position to its next position, without ever splitting masses.
inline std::optional<RightBulkPushPlan> indivisible_right_bulk_push(std::span<const int> p,
                                                                    std::span<const int> q) {
    if (p.size() != q.size())
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("bulk push length");
    for (int x : p)
        if (x < 0)
            return std::nullopt;
    for (int x : q)
        if (x < 0)
            return std::nullopt;
    RightBulkPushPlan out{0, {}};
    std::size_t at = 0;
    for (std::size_t j = 0; j < p.size(); ++j)
        if (q[j] > 0) {
            while (at < p.size() && !p[at])
                ++at;
            const auto l = at;
            std::int64_t sum = 0;
            while (at < p.size() && sum < q[j])
                sum += p[at++];
            if (sum != q[j] || at - 1 > j)
                return std::nullopt;
            out.moves += j - l;
            if (l < j)
                out.sweeps.push_back({l, j});
        }
    while (at < p.size() && !p[at])
        ++at;
    if (at != p.size())
        return std::nullopt;
    std::reverse(out.sweeps.begin(), out.sweeps.end());
    return out;
}
} // namespace eez::daily
