#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualShiftQuorumCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DualShiftQuorumCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t dual_shift_quorum_count(std::span<const std::pair<std::uint32_t, std::uint32_t>> s,
                                             std::uint64_t ga, std::uint64_t gb) {
    using U = std::uint64_t;
    using P = std::pair<U, U>;
    if (s.size() > 24)
        throw std::length_error("shift limit");
    auto gen = [](auto a) {
        std::vector<P> v{P{0, 0}};
        for (auto [x, y] : a) {
            auto n = v.size();
            v.resize(3 * n);
            for (std::size_t i = 0; i < n; ++i) {
                auto [p, q] = v[i];
                v[i] = {p + x, q};
                v[i + n] = {p, q + y};
                v[i + 2 * n] = {p + x, q + y};
            }
        }
        return v;
    };
    auto l = gen(s.first(s.size() / 2)), r = gen(s.subspan(s.size() / 2));
    std::sort(l.begin(), l.end());
    std::sort(r.begin(), r.end(), std::greater<P>{});
    std::vector<U> b;
    for (auto p : r)
        b.push_back(p.second);
    std::sort(b.begin(), b.end());
    b.erase(std::unique(b.begin(), b.end()), b.end());
    std::vector<unsigned> bit(b.size() + 1);
    U ans = 0;
    std::size_t j = 0;
    for (auto [x, y] : l) {
        U na = ga > x ? ga - x : 0, nb = gb > y ? gb - y : 0;
        while (j < r.size() && r[j].first >= na) {
            auto t =
                static_cast<std::size_t>(std::lower_bound(b.begin(), b.end(), r[j].second) - b.begin()) + 1;
            for (; t < bit.size(); t += t & -t)
                ++bit[t];
            ++j;
        }
        auto k = static_cast<std::size_t>(std::lower_bound(b.begin(), b.end(), nb) - b.begin());
        std::size_t less = 0;
        for (; k; k -= k & -k)
            less += bit[k];
        ans += j - less;
    }
    return ans;
}
} // namespace eez::daily
