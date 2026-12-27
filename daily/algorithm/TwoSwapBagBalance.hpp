#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSwapBagBalance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSwapBagBalance.hpp.html
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <numeric>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct TwoSwapBagPlan {
    std::int64_t gap;
    std::vector<std::pair<unsigned, unsigned>> swaps;
};
inline TwoSwapBagPlan two_swap_bag_balance(std::span<const std::int32_t> a, std::span<const std::int32_t> b) {
    using S = std::int64_t;
    using T = std::tuple<S, unsigned, unsigned>;
    if (a.size() > 2000 || b.size() > 2000)
        throw std::length_error("pair table");
    S delta = std::accumulate(a.begin(), a.end(), S{}) - std::accumulate(b.begin(), b.end(), S{});
    auto mag = [](S x) { return x < 0 ? -x : x; };
    TwoSwapBagPlan z{mag(delta), {}};
    for (unsigned i = 0; i < a.size(); ++i)
        for (unsigned j = 0; j < b.size(); ++j) {
            auto g = mag(delta + 2 * (S(b[j]) - a[i]));
            if (g < z.gap)
                z = {g, {std::pair{i, j}}};
        }
    if (!z.gap || a.size() < 2 || b.size() < 2)
        return z;
    std::vector<T> p;
    p.reserve(b.size() * (b.size() - 1) / 2);
    for (unsigned j = 0; j < b.size(); ++j)
        for (unsigned l = 0; l < j; ++l)
            p.emplace_back(2 * (S(b[l]) + b[j]), l, j);
    std::sort(p.begin(), p.end());
    for (unsigned i = 0; i < a.size(); ++i)
        for (unsigned h = 0; h < i; ++h) {
            auto target = 2 * (S(a[h]) + a[i]) - delta;
            auto it = std::lower_bound(p.begin(), p.end(), T{target, 0, 0});
            auto try_one = [&](const T &v) {
                auto [s, j, l] = v;
                auto g = mag(s - target);
                if (g < z.gap)
                    z = {g, {std::pair{h, j}, std::pair{i, l}}};
            };
            if (it != p.end())
                try_one(*it);
            if (it != p.begin())
                try_one(*std::prev(it));
            if (!z.gap)
                return z;
        }
    return z;
}
} // namespace eez::daily
