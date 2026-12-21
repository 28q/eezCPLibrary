#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedMaximumTreePath.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/SignedMaximumTreePath.hpp.html
#include "TreeDiameter.hpp"
#include "../graph/detail/WideGraphSum.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SignedTreePath { std::int64_t weight; std::vector<int> vertices; std::vector<std::size_t> edges; };

inline std::optional<SignedTreePath> maximum_signed_tree_path(std::span<const std::int64_t> vertex_weight,
                                                             std::span<const TreeLengthEdge> edges) {
    using Id=std::size_t;
    using wide_graph_detail::WideSum;
    if (vertex_weight.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("signed tree path vertices");
    const int n=static_cast<int>(vertex_weight.size());
    std::vector<std::vector<Id>> adj(n);
    for (Id i=0;i<edges.size();++i) {
        const auto [u,v,w]=edges[i]; (void)w;
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("signed tree endpoint");
        adj[u].push_back(i); adj[v].push_back(i);
    }
    if (!n) return std::nullopt;
    const Id nil=edges.size();
    std::vector<Id> incoming(n,nil);
    std::vector<int> parent(n,-2),order;
    auto other=[&](Id e,int u) { return edges[e].u==u ? edges[e].v : edges[e].u; };
    for (int r=0;r<n;++r) if (parent[r]==-2) {
        Id start=order.size(); parent[r]=-1; order.push_back(r);
        for (Id i=start;i<order.size();++i) {
            const int u=order[i];
            for (Id e:adj[u]) if (e!=incoming[u]) {
                int v=other(e,u);
                if (parent[v]!=-2) throw std::invalid_argument("maximum path requires forest");
                parent[v]=u; incoming[v]=e; order.push_back(v);
            }
        }
    }
    std::vector<WideSum> downward(n);
    std::vector<Id> first(n,nil);
    WideSum best;
    int middle=-1; Id left=nil,right=nil;
    for (Id i=order.size();i-->0;) {
        const int u=order[i];
        Id a=nil,b=nil;
        WideSum wa,wb;
        for (Id e:adj[u]) if (e!=incoming[u]) {
            const int v=other(e,u);
            const auto value=WideSum(edges[e].length)+downward[v];
            if (value>wa) { wb=wa;b=a;wa=value;a=e; }
            else if (value>wb) { wb=value;b=e; }
        }
        downward[u]=WideSum(vertex_weight[u])+wa;
        first[u]=a;
        const auto candidate=downward[u]+wb;
        if (middle==-1 || candidate>best) { best=candidate;middle=u;left=a;right=b; }
    }
    auto append=[&](SignedTreePath& result,Id edge) {
        for (int v=middle;edge!=nil;edge=first[v]) {
            result.edges.push_back(edge); v=other(edge,v); result.vertices.push_back(v);
        }
    };
    SignedTreePath out{best.narrow(),{},{}};
    append(out,left);
    std::reverse(out.vertices.begin(),out.vertices.end()); std::reverse(out.edges.begin(),out.edges.end());
    out.vertices.push_back(middle); append(out,right);
    return out;
}
}  // namespace eez::daily
