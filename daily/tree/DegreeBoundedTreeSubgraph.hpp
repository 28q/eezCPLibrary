#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DegreeBoundedTreeSubgraph.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DegreeBoundedTreeSubgraph.hpp.html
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
struct TreeDegreeBounds { int lower=0,upper=std::numeric_limits<int>::max(); };
struct TreeDegreeEdge { int u,v; std::int64_t weight; };
enum class TreeDegreeObjective { Maximize, Minimize };
struct DegreeBoundedTreeSubgraph {
    std::int64_t weight;
    std::vector<std::size_t> edges;
    std::vector<int> degree;
};

inline std::optional<DegreeBoundedTreeSubgraph> degree_bounded_tree_subgraph(
    std::span<const TreeDegreeBounds> bounds,std::span<const TreeDegreeEdge> edges,
    TreeDegreeObjective objective=TreeDegreeObjective::Maximize) {
    using I=std::int64_t;
    using Id=std::size_t;
    using Cost=std::optional<I>;
    constexpr I max=std::numeric_limits<I>::max();
    if(bounds.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("bounded degree forest size");
    const int n=static_cast<int>(bounds.size());
    for(auto [low,high]:bounds) if(low<0 || high<low)
        throw std::invalid_argument("invalid forest degree bounds");
    struct Link {int vertex;Id edge;};
    std::vector<std::vector<Link>> g(n),children(n);
    I magnitude=0;
    for(Id i=0;i<edges.size();++i) {
        const auto [u,v,w]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("bounded degree tree vertex");
        if(w< -max) throw std::overflow_error("bounded degree weight magnitude");
        const I a=w<0?-w:w;
        if(a>max-magnitude) throw std::overflow_error("bounded degree absolute weight sum");
        magnitude+=a;
        g[u].push_back({v,i});g[v].push_back({u,i});
    }
    const Id nil=edges.size();
    std::vector<Id> incoming(n,nil);
    std::vector<int> order,roots;
    std::vector<bool> seen(n);
    for(int s=0;s<n;++s) if(!seen[s]) {
        Id at=order.size();
        order.push_back(s);roots.push_back(s);seen[s]=true;
        for(;at<order.size();++at) {
            const int u=order[at];
            for(auto [v,e]:g[u]) if(e!=incoming[u]) {
                if(seen[v]) throw std::invalid_argument("degree-bounded selection requires a forest");
                seen[v]=true;incoming[v]=e;children[u].push_back({v,e});order.push_back(v);
            }
        }
    }

    struct Option {Id edge;I gain;};
    std::vector<std::vector<Option>> options(n);
    std::vector<std::array<int,2>> take(n);
    std::vector<std::array<Cost,2>> dp(n);
    std::vector<bool> selected(edges.size());
    const bool maximize=objective==TreeDegreeObjective::Maximize;
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        I base=0;int forced=0;
        auto& row=options[u];
        for(const auto [v,e]:children[u]) {
            auto [no,yes]=dp[v];
            if(yes) *yes+=edges[e].weight;
            if(!no && !yes) return std::nullopt;
            if(!no) {selected[e]=true;++forced;base+=*yes;}
            else {
                base+=*no;
                if(yes) row.push_back({e,*yes-*no});
            }
        }
        std::sort(row.begin(),row.end(),[&](const Option& a,const Option& b) {
            if(a.gain!=b.gain) return maximize?a.gain>b.gain:a.gain<b.gain;
            return a.edge<b.edge;
        });
        int favorable=0;
        std::vector<I> prefix{0};
        for(auto [e,gain]:row) {
            (void)e;
            if(maximize?gain>0:gain<0) ++favorable;
            prefix.push_back(prefix.back()+gain);
        }
        for(int parent=0;parent<=1;++parent) {
            const int low=std::max(0,bounds[u].lower-forced-parent);
            const int high=std::min(static_cast<int>(row.size()),bounds[u].upper-forced-parent);
            if(low>high) continue;
            const int k=std::clamp(favorable,low,high);
            take[u][parent]=k;dp[u][parent]=base+prefix[k];
        }
    }
    DegreeBoundedTreeSubgraph out{0,{},std::vector<int>(n)};
    for(int root:roots) {
        if(!dp[root][0]) return std::nullopt;
        out.weight+=*dp[root][0];
    }
    for(int u:order) {
        const int parent=incoming[u]!=nil && selected[incoming[u]];
        for(int j=0;j<take[u][parent];++j) selected[options[u][j].edge]=true;
    }
    for(Id i=0;i<edges.size();++i) if(selected[i]) {
        out.edges.push_back(i);++out.degree[edges[i].u];++out.degree[edges[i].v];
    }
    return out;
}
}  // namespace eez::daily
