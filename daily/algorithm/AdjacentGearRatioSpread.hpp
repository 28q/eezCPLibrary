#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentGearRatioSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentGearRatioSpread.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
adjacent_gear_ratio_spread(std::span<const unsigned> front, std::span<const unsigned> rear) {
    using U = std::uint64_t;
    using P = std::pair<U, U>;
    for (auto x : front)
        if (!x || x > 10000)
            throw std::out_of_range("front teeth");
    for (auto x : rear)
        if (!x || x > 10000)
            throw std::out_of_range("rear teeth");
    if (front.empty() || rear.empty())
        return std::nullopt;
    if (front.size() > 1000000 / rear.size())
        throw std::length_error("gear pairs");
    std::vector<P> v;
    for (auto x : front)
        for (auto y : rear)
            v.emplace_back(y, x);
    auto less = [](P a, P b) { return a.first * b.second < b.first * a.second; };
    std::sort(v.begin(), v.end(), less);
    std::optional<P> ans;
    for (std::size_t i = 1; i < v.size(); ++i)
        if (less(v[i - 1], v[i])) {
            P q{v[i].first * v[i - 1].second, v[i].second * v[i - 1].first};
            if (!ans || less(*ans, q))
                ans = q;
        }
    if (ans) {
        auto g = std::gcd(ans->first, ans->second);
        ans->first /= g;
        ans->second /= g;
    }
    return ans;
}
} // namespace eez::daily
