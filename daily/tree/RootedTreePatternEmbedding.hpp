#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RootedTreePatternEmbedding.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/RootedTreePatternEmbedding.hpp.html
#include "../graph/BipartiteMatching.hpp"
#include <concepts>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TreeEmbeddingAnyLabel { bool operator()(int,int) const {return true;} };

template<class Compatible=TreeEmbeddingAnyLabel>
    requires std::predicate<Compatible&,int,int>
std::optional<std::vector<int>> embed_rooted_tree_pattern(
    std::span<const int> pattern_parent,std::span<const int> host_parent,
    std::optional<int> host_anchor=std::nullopt,Compatible compatible={}) {
    using Id=std::size_t;
    constexpr Id max_size=std::numeric_limits<int>::max()-1;
    if(pattern_parent.size()>max_size || host_parent.size()>max_size)
        throw std::length_error("tree embedding vertex count");
    struct Forest {
        std::vector<std::vector<int>> children;
        std::vector<int> order,subtree;
        int roots=0;
    };
    auto make_forest=[](std::span<const int> parents) {
        const int n=static_cast<int>(parents.size());
        Forest forest{std::vector<std::vector<int>>(n),{},std::vector<int>(n,1),0};
        for(int v=0;v<n;++v) {
            const int p=parents[v];
            if(p==-1) forest.order.push_back(v);
            else {
                if(p<0 || p>=n) throw std::out_of_range("tree embedding parent ID");
                forest.children[p].push_back(v);
            }
        }
        forest.roots=static_cast<int>(forest.order.size());
        for(Id i=0;i<forest.order.size();++i) {
            const int u=forest.order[i];
            for(int v:forest.children[u]) forest.order.push_back(v);
        }
        if(forest.order.size()!=parents.size()) throw std::invalid_argument("tree embedding cyclic parents");
        for(auto it=forest.order.rbegin();it!=forest.order.rend();++it) {
            if(parents[*it]>=0) forest.subtree[parents[*it]]+=forest.subtree[*it];
        }
        return forest;
    };
    const auto pattern=make_forest(pattern_parent),host=make_forest(host_parent);
    const int p=static_cast<int>(pattern_parent.size()),h=static_cast<int>(host_parent.size());
    if(host_anchor && (*host_anchor<0 || *host_anchor>=h)) throw std::out_of_range("tree embedding anchor");
    if(p && pattern.roots!=1) throw std::invalid_argument("pattern must be one rooted tree");
    if(!p) return std::vector<int>{};
    if(p>h) return std::nullopt;
    const int root=pattern.order.front();
    std::vector<std::vector<bool>> ok(p,std::vector<bool>(h));
    std::vector<std::pair<int,int>> edges;
    auto pair_children=[&](int u,int v) {
        const auto& l=pattern.children[u];
        const auto& r=host.children[v];
        edges.clear();
        using Limit=std::numeric_limits<int>;
        for(int i=0;i<static_cast<int>(l.size());++i)
            for(int j=0;j<static_cast<int>(r.size());++j) if(ok[l[i]][r[j]]) {
                if(edges.size()==static_cast<Id>(Limit::max())) throw std::length_error("tree embedding matching size");
                edges.emplace_back(i,j);
            }
        return bipartite_matching(static_cast<int>(l.size()),static_cast<int>(r.size()),edges);
    };
    for(auto it=pattern.order.rbegin();it!=pattern.order.rend();++it) {
        const int u=*it;
        for(int v=0;v<h;++v) {
            if(u==root && host_anchor && v!=*host_anchor) continue;
            if(pattern.subtree[u]>host.subtree[v] || pattern.children[u].size()>host.children[v].size() ||
                !std::invoke(compatible,u,v)) continue;
            if(pattern.children[u].empty()) ok[u][v]=true;
            else ok[u][v]=pair_children(u,v).edge_ids.size()==pattern.children[u].size();
        }
    }
    int anchor=-1;
    for(int v=0;v<h;++v) if(ok[root][v]) {anchor=v;break;}
    if(anchor<0) return std::nullopt;
    std::vector<int> image(p,-1);
    image[root]=anchor;
    // Distinct matched host children have disjoint subtrees, so local witnesses compose.
    for(int u:pattern.order) {
        if(pattern.children[u].empty()) continue;
        const int v=image[u];
        const auto matching=pair_children(u,v);
        for(int e:matching.edge_ids) {
            auto [a,b]=edges[e];
            image[pattern.children[u][a]]=host.children[v][b];
        }
    }
    return image;
}

}  // namespace eez::daily
