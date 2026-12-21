#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonMonotoneSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonMonotoneSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

enum class CommonMonotoneOrder { strict,weak };

namespace common_monotone_detail {
template<class A,class B,class Less,class State,class Combine,class Match>
State solve(const A& a,const B& b,CommonMonotoneOrder order,const Less& less,
            State initial,Combine combine,Match match) {
    const auto n = std::size_t(a.size()), m = std::size_t(b.size());
    if (!n || !m) return initial;
    std::vector<State> dp(m,initial);
    for (std::size_t i = 0; i < n; ++i) {
        State best = initial;
        for (std::size_t j = 0; j < m; ++j) {
            if (less(b[j],a[i])) best = combine(best,dp[j]);
            else if (!less(a[i],b[j])) {
                auto previous = dp[j];
                dp[j] = match(previous,best,i,j);
                // Weak mode may use b[j] for future columns, but only from the old row.
                if (order == CommonMonotoneOrder::weak) best = combine(best,previous);
            }
        }
    }
    for (const auto& x : dp) initial = combine(initial,x);
    return initial;
}
}  // namespace common_monotone_detail

template<class A,class B,class Less = std::less<>>
std::size_t lcms_length(const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,
                        Less less = {}) {
    return common_monotone_detail::solve(a,b,order,less,std::size_t{0},
        [](auto x,auto y) { return std::max(x,y); },
        [](auto x,auto y,auto,auto) { return std::max(x,y+1); });
}

template<class A,class B,class Less = std::less<>>
std::vector<std::pair<std::size_t,std::size_t>> lcms_witness(
    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less less = {}) {
    struct Trace { std::size_t a,b,prev; };
    struct State { std::size_t length = 0,end = 0; };
    std::vector<Trace> nodes(1);
    const auto last = common_monotone_detail::solve(a,b,order,less,State{},
        [](State x,State y) { return y.length > x.length ? y : x; },
        [&](State old,State best,std::size_t i,std::size_t j) {
            if (best.length < old.length) return old;
            const auto id = nodes.size();
            nodes.push_back({i,j,best.end});
            return State{best.length+1,id};
        });
    std::vector<std::pair<std::size_t,std::size_t>> out;
    out.reserve(last.length);
    for (auto i = last.end; i; i = nodes[i].prev) out.emplace_back(nodes[i].a,nodes[i].b);
    std::reverse(out.begin(),out.end());
    return out;
}

// The count is of pairs of index embeddings, not distinct value sequences.
template<class A,class B,class Count,class Add,class Less = std::less<>>
std::pair<std::size_t,Count> lcms_count_with(
    const A& a,const B& b,Count one,Add add,CommonMonotoneOrder order = CommonMonotoneOrder::strict,
    Less less = {}) {
    using State = std::pair<std::size_t,Count>;
    const auto combine = [&](const State& x,const State& y) -> State {
        if (x.first > y.first || y.first == 0) return x;
        if (y.first > x.first) return y;
        return {x.first,add(x.second,y.second)};
    };
    return common_monotone_detail::solve(a,b,order,less,State{0,std::move(one)},combine,
        [&](const State& old,const State& best,auto,auto) {
            return combine(old,State{best.first+1,best.second});
        });
}

template<class A,class B,class Less = std::less<>>
std::pair<std::size_t,std::optional<std::uint64_t>> lcms_count(
    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less less = {}) {
    using C = std::optional<std::uint64_t>;
    return lcms_count_with(a,b,C{1},[](C x,C y) -> C {
        if (!x || !y || *y > std::numeric_limits<std::uint64_t>::max()-*x) return std::nullopt;
        return *x+*y;
    },order,std::move(less));
}

}  // namespace eez::daily
