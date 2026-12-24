#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCappedRangeIncrement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCappedRangeIncrement.hpp.html
#include "UnitRangeAdditionTransform.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>

namespace eez::daily {
namespace capped_increment_detail {
using Z=std::size_t;
using U=std::uint64_t;
struct Open { Z left, deadline; U active; };

inline void validate(std::span<const Z> b, Z n) {
    if (b.size()!=n) throw std::invalid_argument("range increment: one right endpoint per start");
    for (Z i=0;i<n;++i)
        if (b[i]<i || b[i]>n || (i && b[i]<b[i-1]))
            throw std::invalid_argument("range increment: nondecreasing exclusive right bounds required");
}

template<bool witness, class P, class Q, class End>
std::optional<UnitRangeAdditionPlan> solve(const P& p,const Q& q,End end) {
    using A=std::remove_cvref_t<decltype(p[0])>;
    using B=std::remove_cvref_t<decltype(q[0])>;
    static_assert(std::signed_integral<A> && std::signed_integral<B> &&
                  std::numeric_limits<A>::digits<=63 && std::numeric_limits<B>::digits<=63);
    static_assert(std::numeric_limits<Z>::digits<=64);
    if (p.size()!=q.size()) return std::nullopt;
    const Z n=p.size();
    std::deque<Open> pending;
    UnitRangeAdditionPlan result;
    U live=0;
    auto close=[&](Z right,U num) {
        auto& g=pending.front();
        if constexpr (witness) result.batches.push_back({g.left,right,1,num});
        g.active-=num; live-=num;
        if (!g.active) pending.pop_front();
    };
    for (Z i=0;i<n;++i) {
        const std::int64_t a=p[i],b=q[i];
        if (a>b) return std::nullopt;
        const U demand=static_cast<U>(b)-static_cast<U>(a);
        while (!pending.empty() && pending.front().deadline<=i) close(i,pending.front().active);
        while (live>demand) close(i,std::min(live-demand,pending.front().active));
        if (live<demand) {
            const Z deadline=end(i);
            if (deadline==i) return std::nullopt; // no interval can cover this point
            const U need=demand-live;
            pending.push_back({i,deadline,need});
            result.count.lo+=need;
            result.count.hi+=result.count.lo<need;
            live=demand;
        }
    }
    if constexpr (witness) while (!pending.empty()) close(n,pending.front().active);
    return result;
}
} // namespace capped_increment_detail

// Increment all entries on [l,r), 1 <= r-l <= k, by exactly +1 (never -1).
template<class P,class Q>
std::optional<UnitRangeAdditionCount> length_capped_range_increment_count(
        const P& p,const Q& q,std::size_t k) {
    const std::size_t n=p.size();
    if (k>=n) return unit_range_addition_count(p,q,UnitRangeAdditionMode::increment_only);
    auto r=capped_increment_detail::solve<false>(p,q,[=](std::size_t i){return i+std::min(k,n-i);});
    if (!r) return std::nullopt;
    return r->count;
}
template<class P,class Q>
std::optional<UnitRangeAdditionPlan> length_capped_range_increment_plan(
        const P& p,const Q& q,std::size_t k) {
    const std::size_t n=p.size();
    if (k>=n) return unit_range_addition_plan(p,q,UnitRangeAdditionMode::increment_only);
    return capped_increment_detail::solve<true>(p,q,[=](std::size_t i){return i+std::min(k,n-i);});
}

// Variant: an interval beginning at l may end at any l < r <= max_right[l].
// max_right must be nondecreasing, i <= max_right[i] <= n; i itself forbids that start.
template<class P,class Q>
std::optional<UnitRangeAdditionCount> right_capped_range_increment_count(
        const P& p,const Q& q,std::span<const std::size_t> max_right) {
    if (p.size()!=q.size()) return std::nullopt;
    capped_increment_detail::validate(max_right,p.size());
    auto r=capped_increment_detail::solve<false>(p,q,[&](std::size_t i){return max_right[i];});
    if (!r) return std::nullopt;
    return r->count;
}
template<class P,class Q>
std::optional<UnitRangeAdditionPlan> right_capped_range_increment_plan(
        const P& p,const Q& q,std::span<const std::size_t> max_right) {
    if (p.size()!=q.size()) return std::nullopt;
    capped_increment_detail::validate(max_right,p.size());
    return capped_increment_detail::solve<true>(p,q,[&](std::size_t i){return max_right[i];});
}
} // namespace eez::daily
