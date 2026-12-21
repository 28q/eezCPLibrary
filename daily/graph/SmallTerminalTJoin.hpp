#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalTJoin.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TJoinEdge { int u,v; std::int64_t weight; };
struct TJoinResult { std::int64_t weight; std::vector<std::size_t> edges; };

// The odd-degree vertices of the returned edge subset are exactly terminals.
inline std::optional<TJoinResult> minimum_small_terminal_t_join(
    int n,std::span<const TJoinEdge> edges,std::span<const int> terminals) {
    using U=std::uint64_t;
    using Id=std::size_t;
    using Mask=std::uint32_t;
    constexpr U inf=std::numeric_limits<U>::max();
    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();
    if(n<0) throw std::invalid_argument("negative T-join vertex count");
    if(terminals.size()>22) throw std::length_error("at most 22 T-join terminals");
    auto check=[&](int v) {
        if(v<0 || v>=n) throw std::out_of_range("T-join vertex");
    };
    std::vector<bool> marked(n);
    for(int v:terminals) {
        check(v);
        if(marked[v]) throw std::invalid_argument("duplicate T-join terminal");
        marked[v]=true;
    }
    U total=0;
    std::vector<std::vector<Id>> adj(n);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v,w]=edges[i];check(u);check(v);
        if(w<0) throw std::invalid_argument("negative T-join weight");
        if(U(w)>max_cost-total) throw std::overflow_error("T-join input weight sum");
        total+=U(w);
        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}
    }
    const auto k=static_cast<unsigned>(terminals.size());
    if(k&1U) return std::nullopt;
    if(!k) return TJoinResult{0,{}};
    auto other=[&](Id e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};
    auto shortest=[&](int source,std::vector<Id>* pred) {
        using Item=std::pair<U,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
        std::vector<U> d(n,inf);
        if(pred) pred->assign(n,edges.size());
        d[source]=0;queue.emplace(0,source);
        while(!queue.empty()) {
            auto [dist,u]=queue.top();queue.pop();
            if(d[u]!=dist) continue;
            for(Id e:adj[u]) {
                int v=other(e,u);
                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.
                if(cost<=total && cost<d[v]) {
                    d[v]=cost;
                    if(pred) (*pred)[v]=e;
                    queue.emplace(cost,v);
                }
            }
        }
        return d;
    };
    std::vector<std::vector<U>> distance(k,std::vector<U>(k));
    for(unsigned i=0;i+1<k;++i) {
        const auto d=shortest(terminals[i],nullptr);
        for(unsigned j=i+1;j<k;++j) distance[i][j]=d[terminals[j]];
    }

    const Mask count=Mask{1}<<k;
    std::vector<U> dp(count,inf);
    std::vector<unsigned char> matched(count);
    dp[0]=0;
    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1)) {
        const auto i=std::countr_zero(mask);
        const Mask rest=mask^(Mask{1}<<i);
        for(Mask choices=rest;choices;choices&=choices-1) {
            const auto j=std::countr_zero(choices);
            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];
            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {
                dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);
            }
        }
    }
    if(dp.back()==inf) return std::nullopt;
    std::vector<bool> selected(edges.size());
    std::vector<Id> predecessor;
    for(Mask mask=count-1;mask;) {
        const auto i=std::countr_zero(mask);
        const auto j=matched[mask];
        const int s=terminals[i];
        (void)shortest(s,&predecessor);
        for(int v=terminals[j];v!=s;) {
            const Id e=predecessor[v];
            selected[e]=!selected[e];v=other(e,v);
        }
        mask^=(Mask{1}<<i)|(Mask{1}<<j);
    }
    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};
    for(Id i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);
    return ans;
}
}  // namespace eez::daily
