#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMassPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeMassPartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MassCutEdge { int u,v; std::uint64_t cost; };
struct MassPartition { std::uint64_t cost; std::vector<std::size_t> cut_edges; std::vector<int> component; };

inline std::optional<MassPartition> partition_tree_mass(std::span<const std::size_t> mass,
    std::span<const MassCutEdge> edges,std::size_t capacity) {
    using Id=std::size_t;
    using W=std::uint64_t;
    if (mass.size()>static_cast<Id>(std::numeric_limits<int>::max()) ||
        capacity==std::numeric_limits<Id>::max()) throw std::length_error("mass partition size");
    const int n=static_cast<int>(mass.size());
    const Id width=capacity+1,nil=edges.size();
    std::vector<std::vector<Id>> adj(n);
    W max_cost=0;
    for (Id i=0;i<edges.size();++i) {
        const auto [u,v,w]=edges[i];
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("mass partition edge");
        if (w>std::numeric_limits<W>::max()-max_cost) throw std::overflow_error("mass cut cost sum");
        max_cost+=w;
        adj[u].push_back(i); adj[v].push_back(i);
    }
    auto other=[&](Id e,int a) { return edges[e].u==a ? edges[e].v : edges[e].u; };
    std::vector<int> parent(n,-2),order,roots;
    std::vector<Id> incoming(n,nil);
    for (int s=0;s<n;++s) if (parent[s]==-2) {
        Id start=order.size();parent[s]=-1;roots.push_back(s);order.push_back(s);
        for (Id i=start;i<order.size();++i) {
            const int u=order[i];
            for (Id e:adj[u]) if (e!=incoming[u]) {
                const int v=other(e,u);
                if (parent[v]!=-2) throw std::invalid_argument("mass partition requires a forest");
                parent[v]=u;incoming[v]=e;order.push_back(v);
            }
        }
    }
    for (Id w:mass) if (w>capacity) return std::nullopt;
    struct Record { Id child_mass; bool cut; };
    std::vector<std::vector<std::optional<W>>> dp(n);
    std::vector<std::vector<Record>> choice(n);
    std::vector<Id> best(n);
    for (Id i=order.size();i-->0;) {
        const int u=order[i];
        auto& d=dp[u];
        d.resize(width); d[mass[u]]=0;
        for (Id e:adj[u]) if (e!=incoming[u]) {
            const int v=other(e,u);
            const auto& h=dp[v];
            std::vector<std::optional<W>> next(width);
            choice[v].resize(width);
            auto relax=[&](Id at,W val,Id child,bool cut) {
                if (!next[at] || val<*next[at]) { next[at]=val;choice[v][at]={child,cut}; }
            };
            for (Id a=0;a<width;++a) if (d[a]) {
                relax(a,*d[a]+*h[best[v]]+edges[e].cost,best[v],true);
                for (Id b=0;b<=capacity-a;++b) if (h[b]) relax(a+b,*d[a]+*h[b],b,false);
            }
            d.swap(next);
        }
        Id j=0;
        while (!d[j]) ++j; // Cutting all child edges is always feasible.
        best[u]=j;
        for (;j<width;++j) if (d[j] && *d[j]<*d[best[u]]) best[u]=j;
    }
    MassPartition result{0,{},std::vector<int>(n)};
    std::vector<bool> cut(edges.size());
    std::vector<std::pair<int,Id>> jobs;
    for (int r:roots) { jobs.emplace_back(r,best[r]);result.cost+=*dp[r][best[r]]; }
    for (Id i=0;i<jobs.size();++i) {
        auto [u,s]=jobs[i];
        for (auto it=adj[u].rbegin();it!=adj[u].rend();++it) if (*it!=incoming[u]) {
            const int v=other(*it,u);
            const auto [mass_v,separate]=choice[v][s];
            jobs.emplace_back(v,mass_v);
            if (separate) cut[*it]=true; else s-=mass_v;
        }
    }
    int components=0;
    for (int u:order)
        result.component[u]=parent[u]==-1 || cut[incoming[u]] ? components++ : result.component[parent[u]];
    for (Id e=0;e<cut.size();++e) if (cut[e]) result.cut_edges.push_back(e);
    return result;
}
}  // namespace eez::daily
