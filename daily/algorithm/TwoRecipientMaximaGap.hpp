#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRecipientMaximaGap.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRecipientMaximaGap.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct TwoRecipientGapPlan {
    std::uint64_t gap;
    std::vector<bool> second;
};
inline std::optional<TwoRecipientGapPlan>
two_recipient_maxima_gap(std::span<const std::pair<std::int32_t, std::int32_t>> a) {
    if (a.size() < 2)
        return std::nullopt;
    using S = std::int64_t;
    using U = std::uint64_t;
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(), p.end(), std::size_t{0});
    std::sort(p.begin(), p.end(),
              [&](auto i, auto j) { return a[i].first != a[j].first ? a[i].first < a[j].first : i < j; });
    auto n = p.size();
    constexpr S low = std::numeric_limits<S>::min();
    std::vector<S> suf(n + 1, low);
    for (std::size_t i = n; i--;)
        suf[i] = std::max(suf[i + 1], S(a[p[i]].second));
    std::map<S, std::size_t> prev;
    U best = std::numeric_limits<U>::max();
    std::size_t cut = n, bonus = n;
    for (std::size_t i = 0; i < n; ++i) {
        S x = a[p[i]].first;
        auto offer = [&](S y, std::size_t b) {
            if (y == low)
                return;
            U d = x < y ? U(y - x) : U(x - y);
            if (d < best) {
                best = d;
                cut = i;
                bonus = b;
            }
        };
        offer(suf[i + 1], n);
        auto it = prev.lower_bound(x);
        if (it != prev.end())
            offer(std::max(suf[i + 1], it->first), it->second);
        if (it != prev.begin()) {
            --it;
            offer(std::max(suf[i + 1], it->first), it->second);
        }
        prev[a[p[i]].second] = p[i];
    }
    TwoRecipientGapPlan z{best, std::vector<bool>(n)};
    for (std::size_t i = cut + 1; i < n; ++i)
        z.second[p[i]] = true;
    if (bonus < n)
        z.second[bonus] = true;
    return z;
}
} // namespace eez::daily
