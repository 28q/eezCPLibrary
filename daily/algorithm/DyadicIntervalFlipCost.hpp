#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicIntervalFlipCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicIntervalFlipCost.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DyadicFlipAnswer {std::int64_t cost;std::vector<std::size_t> heap_nodes;};
// N is a power of two. Root=1, children of v=2v,2v+1, leaf i=N+i.
// price has 2N entries; index zero is unused, -1 prohibits the interval.
inline std::optional<DyadicFlipAnswer> dyadic_interval_flip_cost(
        std::span<const int> p, std::span<const int> q,std::span<const int> price) {
    const auto n=p.size();
    if (n!=q.size() || (n && (n&(n-1)))) return std::nullopt;
    if (n>std::size_t(std::numeric_limits<int>::max())/2) throw std::length_error("sequence too long");
    if (price.size()!=2*n) return std::nullopt;
    if (!n) return DyadicFlipAnswer{0,{}};
    for (std::size_t i=0;i<n;++i)
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;
    constexpr auto INF=std::numeric_limits<std::int64_t>::max();
    std::vector<std::array<std::int64_t,2>> dp(2*n);
    std::vector<std::array<bool,2>> take(2*n);
    for (std::size_t v=2*n;--v;) {
        if (price[v]<-1) return std::nullopt;
        std::int64_t below[2];
        for (int s=0;s<2;++s) {
            if (v>=n) below[s]=((p[v-n]^s)==q[v-n]?0:INF);
            else {
                const auto a=dp[2*v][s],b=dp[2*v+1][s];
                below[s]=(a==INF || b==INF)?INF:a+b;
            }
        }
        for (int s=0;s<2;++s) {
            const auto alt=(price[v]<0 || below[1-s]==INF)?INF:below[1-s]+price[v];
            take[v][s]=alt<below[s];dp[v][s]=std::min(alt,below[s]);
        }
    }
    if (dp[1][0]==INF) return std::nullopt;
    DyadicFlipAnswer ans{dp[1][0],{}};
    std::vector<std::pair<std::size_t,int>> todo;
    todo.emplace_back(1,0);
    while (!todo.empty()) {
        auto [v,s]=todo.back();todo.pop_back();
        if(take[v][s]) {ans.heap_nodes.push_back(v);s^=1;}
        if(v<n) {todo.emplace_back(2*v+1,s);todo.emplace_back(2*v,s);}
    }
    return ans;
}
}  // namespace eez::daily
