#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceMoments.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MomentTreeEdge { int u,v; std::int64_t length; };

template<class Ring>
std::vector<std::vector<Ring>> tree_distance_moments(
    std::span<const Ring> mass,std::span<const MomentTreeEdge> edges,std::size_t degree) {
    using Size=std::size_t;
    if (mass.size()>static_cast<Size>(std::numeric_limits<int>::max()) || degree==std::numeric_limits<Size>::max())
        throw std::length_error("tree moment size");
    const int n=static_cast<int>(mass.size());
    std::vector<std::vector<std::pair<int,std::int64_t>>> g(n);
    for (auto [u,v,d]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("tree moment endpoint");
        if (d<0) throw std::invalid_argument("negative tree distance");
        g[u].emplace_back(v,d); g[v].emplace_back(u,d);
    }
    std::vector<int> parent(n,-2),order;
    std::vector<std::int64_t> upward(n);
    for (int root=0;root<n;++root) if (parent[root]==-2) {
        Size first=order.size(); order.push_back(root); parent[root]=-1;
        for (Size i=first;i<order.size();++i) {
            const int u=order[i];
            for (auto [v,d]:g[u]) if (v!=parent[u]) {
                if (parent[v]!=-2) throw std::invalid_argument("expected a forest");
                parent[v]=u; upward[v]=d; order.push_back(v);
            }
        }
    }
    if (!n) return {};
    std::vector<std::vector<Ring>> binom(degree+1);
    for (Size i=0;i<=degree;++i) {
        binom[i].assign(i+1,Ring{1});
        for (Size j=1;j<i;++j) binom[i][j]=binom[i-1][j-1]+binom[i-1][j];
    }
    std::vector<Ring> power(degree+1),shift(degree+1),other(degree+1);
    auto translate=[&](const std::vector<Ring>& a,std::int64_t d) {
        power[0]=Ring{1};
        for (Size k=1;k<=degree;++k) power[k]=power[k-1]*Ring(d);
        for (Size k=0;k<=degree;++k) {
            shift[k]=Ring{};
            for (Size j=0;j<=k;++j) shift[k]=shift[k]+binom[k][j]*power[k-j]*a[j];
        }
    };
    std::vector<std::vector<Ring>> sub(n,std::vector<Ring>(degree+1));
    for (int v=0;v<n;++v) sub[v][0]=mass[v];
    for (Size i=order.size();i-->0;) {
        const int v=order[i],p=parent[v];
        if (p<0) continue;
        translate(sub[v],upward[v]);
        for (Size k=0;k<=degree;++k) sub[p][k]=sub[p][k]+shift[k];
    }
    auto answer=sub;
    for (int v:order) if (parent[v]>=0) {
        translate(sub[v],upward[v]);
        for (Size k=0;k<=degree;++k) other[k]=answer[parent[v]][k]-shift[k];
        translate(other,upward[v]);
        for (Size k=0;k<=degree;++k) answer[v][k]=sub[v][k]+shift[k];
    }
    return answer;
}
}  // namespace eez::daily
