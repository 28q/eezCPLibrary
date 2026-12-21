#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MaximumDensitySubgraph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MaximumDensitySubgraph.hpp.html
#include "MaxFlow.hpp"
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DensityEdge { int a,b; long long weight; };
struct DensitySubgraph { long long numerator,denominator; std::vector<int> vertices; };

inline DensitySubgraph maximum_density_subgraph(int n,std::span<const DensityEdge> edges) {
    using W=long long;
    if (n<0) throw std::invalid_argument("negative density graph size");
    constexpr W max=std::numeric_limits<W>::max();
    if (n>std::numeric_limits<int>::max()-2) throw std::length_error("density network size");
    std::vector<W> origin_weight(n);
    W total=0;
    for (auto [a,b,w]:edges) {
        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range("density edge endpoint");
        if (w<0) throw std::invalid_argument("negative density edge weight");
        if (w>max-total) throw std::overflow_error("density edge sum");
        total+=w; origin_weight[a]+=w;
    }
    if (!n) return {0,1,{}};
    DensitySubgraph best{0,1,{0}};
    const int source=n,sink=n+1;
    while (total) {
        if (best.denominator>max/total) throw std::overflow_error("density scaled edge sum");
        const W bound=best.denominator*total;
        MaxFlow network(sink+1);
        // Orient each undirected edge once, arbitrarily. Its source charge
        // is erased exactly when both endpoints lie on the selected side:
        // selecting only the tail incurs an equally large crossing arc.
        for (int v=0;v<n;++v) {
            if (origin_weight[v]) network.add_edge(source,v,best.denominator*origin_weight[v]);
            if (best.numerator) network.add_edge(v,sink,best.numerator);
        }
        for (auto [a,b,w]:edges) if (a!=b && w) network.add_edge(a,b,best.denominator*w);
        if (network.flow(source,sink,bound)==bound) break;
        const auto side=network.min_cut(source);
        W internal=0;
        for (auto [a,b,w]:edges) if (side[a] && side[b]) internal+=w;
        best.vertices.clear();
        for (int v=0;v<n;++v) if (side[v]) best.vertices.push_back(v);
        const W count=static_cast<W>(best.vertices.size());
        const W gcd=std::gcd(internal,count);
        best.numerator=internal/gcd; best.denominator=count/gcd;
    }
    return best;
}
}  // namespace eez::daily
