#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KBestSpanningTrees.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KBestSpanningTrees.hpp.html
#include "KruskalForest.hpp"
#include "detail/WideGraphSum.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RankedSpanningTree { std::int64_t weight; std::vector<std::size_t> edges; };

// Lawler partitioning: each child forbids the first differing edge of its parent optimum.
inline std::vector<RankedSpanningTree> k_best_spanning_trees(
    int n,std::span<const KruskalEdge> edges,std::size_t k) {
    using Id=std::size_t;
    using wide_graph_detail::WideSum;
    if (n<0) throw std::invalid_argument("negative ranked spanning-tree size");
    for (auto [u,v,w]:edges) {
        (void)w; if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("ranked spanning-tree edge");
    }
    if (!k) return {};
    if (!n) return {{0,{}}};
    std::vector<Id> ranks(edges.size()); std::iota(ranks.begin(),ranks.end(),Id{0});
    std::sort(ranks.begin(),ranks.end(),[&](Id a,Id b){
        return std::pair{edges[a].weight,a}<std::pair{edges[b].weight,b};
    });
    struct Problem {
        std::vector<Id> forced,forbidden,tree;
        WideSum weight;
    };
    auto solve=[&](const std::vector<Id>& forced,const std::vector<Id>& forbidden)->std::optional<Problem> {
        std::vector<bool> blocked(edges.size());
        for (Id e:forbidden) blocked[e]=true;
        Problem p{forced,forbidden,{},WideSum{}};
        UnionFind uf(n);
        auto take=[&](Id e) {
            const auto [u,v,w]=edges[e];
            if (!uf.merge(u,v)) return false;
            p.tree.push_back(e); p.weight=p.weight+WideSum(w);
            return true;
        };
        for (Id e:forced) if (blocked[e] || !take(e)) return std::nullopt;
        for (Id e:ranks) {
            if (p.tree.size()==static_cast<Id>(n-1)) break;
            if (!blocked[e]) take(e);
        }
        if (p.tree.size()!=static_cast<Id>(n-1)) return std::nullopt;
        return p;
    };
    auto greater=[](const Problem& a,const Problem& b) {return a.weight>b.weight;};
    std::priority_queue<Problem,std::vector<Problem>,decltype(greater)> queue(greater);
    if (auto p=solve({},{})) queue.push(std::move(*p));
    std::vector<RankedSpanningTree> out;
    while (!queue.empty() && out.size()<k) {
        auto p=queue.top(); queue.pop();
        out.push_back({p.weight.narrow(),p.tree});
        if (out.size()==k) break;
        // solve pushes the forced edges at the front, in their given order.
        for (Id i=p.forced.size();i<p.tree.size();++i) {
            const Id e=p.tree[i];
            p.forbidden.push_back(e);
            if (auto child=solve(p.forced,p.forbidden)) queue.push(std::move(*child));
            p.forbidden.pop_back(); p.forced.push_back(e);
        }
    }
    return out;
}
}  // namespace eez::daily
