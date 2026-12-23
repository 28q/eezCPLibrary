#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoundSwapPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TwoRoundSwapPlan {
    std::array<std::vector<std::pair<int,int>>,2> rounds;
    std::size_t count() const { return rounds[0].size()+rounds[1].size(); }
};

// Apply a subset of first, then a subset of second; each pass is a matching.
// Return the fewest selected unit-cost swaps. Values need equality only.
template<class Seq>
std::optional<TwoRoundSwapPlan> two_round_swap_plan(const Seq& p, const Seq& q,
    std::span<const std::pair<int,int>> first,std::span<const std::pair<int,int>> second) {
    using S = std::size_t;
    if (p.size()!=q.size()) return std::nullopt;
    if (p.size()>static_cast<S>(std::numeric_limits<int>::max()))
        throw std::length_error("too many swap positions");
    const int n=static_cast<int>(p.size());
    constexpr S none=std::numeric_limits<S>::max();
    struct Group { int round, a,b; };
    std::vector<Group> g;
    std::array<std::vector<S>,2> at{std::vector<S>(n,none),std::vector<S>(n,none)};
    for (int t=0; t<2; ++t) {
        auto group=[&](int a,int b) { at[t][a]=at[t][b]=g.size(); g.push_back({t,a,b}); };
        for (auto [a,b] : t?second:first) {
            if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range("swap endpoint");
            if (at[t][a]!=none || at[t][b]!=none) throw std::invalid_argument("not a matching");
            group(a,b);
        }
        for (int i=0;i<n;++i) if (at[t][i]==none) group(i,i);
    }
    // Each position is an edge between its two groups. Non-singleton groups
    // have degree 2, singleton groups degree 1. Parallel edges form 2-cycles.
    auto partner=[&](int t,int i){const auto& v=g[at[t][i]]; return i==v.a?v.b:v.a;};
    auto compatible=[&](int pos,int t,int left,int right){
        if (t) std::swap(left,right);
        return p[left?partner(0,pos):pos] == q[right?partner(1,pos):pos];
    };
    std::vector<bool> done(g.size());
    std::vector<S> nodes;
    std::vector<int> edges;
    std::vector<std::array<unsigned char,2>> trace;
    std::vector<unsigned char> chosen;
    const S inf=static_cast<S>(n)+1;
    TwoRoundSwapPlan result;
    auto component=[&](S start) {
        nodes.clear(); edges.clear();
        S v=start; int prev=-1; bool cycle=false;
        while (true) {
            nodes.push_back(v); done[v]=true;
            const auto [t,a,b]=g[v];
            const int i = a!=prev?a:(b!=prev?b:-1);
            if (i<0) break;
            edges.push_back(i); v=at[1-t][i]; prev=i;
            if (v==start) {cycle=true;break;}
        }
        const S m=nodes.size(); trace.resize(m); chosen.resize(m);
        S best=inf;
        for (int seed=0; seed<=int(g[start].a!=g[start].b); ++seed) {
            std::array<S,2> dp{inf,inf}; dp[seed]=static_cast<S>(seed);
            for (S j=1;j<m;++j) {
                std::array<S,2> next{inf,inf};
                const auto& now=g[nodes[j]];
                for (int x=0;x<2;++x) if (dp[x]<inf)
                    for (int y=0;y<=int(now.a!=now.b);++y)
                        if (dp[x]+y<next[y] && compatible(edges[j-1],g[nodes[j-1]].round,x,y)) {
                            next[y]=dp[x]+y;trace[j][y]=static_cast<unsigned char>(x);
                        }
                dp=next;
            }
            for (int last=0;last<2;++last) if (dp[last]<best &&
                 (!cycle || compatible(edges.back(),g[nodes.back()].round,last,seed))) {
                best=dp[last];chosen.back()=static_cast<unsigned char>(last);
                for (S j=m-1;j>0;--j) chosen[j-1]=trace[j][chosen[j]];
            }
        }
        if (best==inf) return false;
        for (S j=0;j<m;++j) if (chosen[j]) {
            const auto [t,a,b]=g[nodes[j]]; result.rounds[t].emplace_back(a,b);
        }
        return true;
    };
    for (S v=0;v<g.size();++v) if (g[v].a==g[v].b && !done[v] && !component(v))
        return std::nullopt;
    for (S v=0;v<g.size();++v) if (!done[v] && !component(v)) return std::nullopt;
    return result;
}

} // namespace eez::daily
