// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingMultisetTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingMultisetTransform.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct HalvingMultisetMatch {
    std::size_t target_index;
    unsigned halvings; // 0..64; repeat x /= 2, do not shift a uint64_t by 64.
};
struct HalvingMultisetPlan {
    std::uint64_t operations;
    std::vector<HalvingMultisetMatch> by_source;
};

namespace halving_multiset_detail {
using U = std::uint64_t;
using Entry = std::tuple<U, unsigned, std::size_t>;
// The descendants of x are the words with binary prefix x. Left alignment
// followed by length orders a prefix before its zero-padded extensions.
inline Entry key(U x, std::size_t i) {
    unsigned d = static_cast<unsigned>(std::bit_width(x));
    return {d ? x << (64 - d) : U{0}, d, i};
}
template<class Emit>
inline bool match(std::span<const U> p, std::span<const U> q, Emit emit) {
    if (p.size() != q.size()) return false;
    std::set<Entry> available;
    for (std::size_t i=0; i<p.size(); ++i) available.insert(key(p[i], i));
    std::vector<std::size_t> order(q.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    // Every proper descendant is larger than its ancestor.
    std::sort(order.begin(), order.end(), [&](auto i, auto j) { return q[i] > q[j]; });
    for (auto j : order) {
        const U to = q[j];
        auto it = available.lower_bound(key(to,0));
        if (it == available.end()) return false;
        auto [left, d, i] = *it;
        (void)left;
        const auto h = static_cast<unsigned>(std::bit_width(to));
        if (d < h || (h != 0 && (p[i] >> (d-h)) != to)) return false;
        emit(i,j,d-h);
        available.erase(it);
    }
    return true;
}
struct Count {
    U value = 0;
    bool overflow = false;
    void add(unsigned d) {
        if (d > std::numeric_limits<U>::max()-value) overflow = true;
        else value += d;
    }
    U exact() const {
        if (overflow) throw std::overflow_error("halving operation count exceeds uint64_t");
        return value;
    }
};
} // namespace halving_multiset_detail

inline bool halving_multiset_can_transform(std::span<const std::uint64_t> p,
                                          std::span<const std::uint64_t> q) {
    return halving_multiset_detail::match(p,q,[](auto,auto,auto){});
}
inline std::optional<std::uint64_t> halving_multiset_min_operations(
        std::span<const std::uint64_t> p, std::span<const std::uint64_t> q) {
    halving_multiset_detail::Count count;
    if (!halving_multiset_detail::match(p,q,[&](auto,auto,unsigned d){count.add(d);})) return std::nullopt;
    return count.exact();
}
inline std::optional<HalvingMultisetPlan> halving_multiset_plan(
        std::span<const std::uint64_t> p, std::span<const std::uint64_t> q) {
    if (p.size() != q.size()) return std::nullopt;
    HalvingMultisetPlan w{0,std::vector<HalvingMultisetMatch>(p.size())};
    halving_multiset_detail::Count count;
    if (!halving_multiset_detail::match(p,q,[&](std::size_t i,std::size_t j,unsigned d) {
        w.by_source[i]={j,d}; count.add(d);
    })) return std::nullopt;
    w.operations = count.exact();
    return w;
}
} // namespace eez::daily
