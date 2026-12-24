#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedUnitIncrement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedUnitIncrement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoEndedIncrementBatch { std::size_t left,right; std::int64_t times; };
struct TwoEndedIncrementAnswer { std::int64_t moves; std::vector<TwoEndedIncrementBatch> batches; };
// Every move increments one nonempty prefix or suffix by 1.
inline std::optional<TwoEndedIncrementAnswer> two_ended_unit_increment(
        std::span<const int> p, std::span<const int> q) {
    if (p.size()!=q.size()) return std::nullopt;
    const auto n=p.size();
    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error("sequence too long");
    TwoEndedIncrementAnswer a{0,{}};
    if (!n) return a;
    auto prev=std::int64_t(q[0])-p[0],available=prev;
    if (prev<0) return std::nullopt;
    for (std::size_t i=1;i<n;++i) {
        const auto cur=std::int64_t(q[i])-p[i], delta=cur-prev;
        if (delta<0) {
            if (-delta>available) return std::nullopt;
            available+=delta; a.batches.push_back({0,i,-delta}); a.moves-=delta;
        } else if (delta>0) {
            a.batches.push_back({i,n,delta}); a.moves+=delta;
        }
        prev=cur;
    }
    if (available) {a.batches.push_back({0,n,available});a.moves+=available;}
    return a;
}
}  // namespace eez::daily
