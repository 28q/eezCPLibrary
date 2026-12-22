#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeTrussness.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html
#include "../../daily/graph/KCoreDecomposition.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Per input edge, the largest k such that it survives (k-2)-triangle-support peeling.
inline std::vector<int> edge_trussness(int n, std::span<const std::pair<int,int>> edges) {
    using Arc = std::pair<int,int>; // (vertex, original edge id)
    std::vector<std::vector<Arc>> out;
    {
        const auto kcore = eez::daily::k_core_decomposition(n,edges); // also validates endpoints
        std::vector<int> rank(n);
        for (int i=0; i<n; ++i) rank[kcore.order[i]]=i;
        out.resize(n);
        for (int i=0; i<static_cast<int>(edges.size()); ++i) {
            auto [u,v] = edges[i];
            if (rank[u]>rank[v]) std::swap(u,v);
            out[u].push_back({v,i});
        }
    }
    std::vector<int> mark(n,-1);
    for (int u=0; u<n; ++u) for (auto [v,id] : out[u]) {
        (void)id;
        if (mark[v]==u) throw std::invalid_argument("parallel truss edges");
        mark[v]=u;
    }
    std::fill(mark.begin(),mark.end(),-1);
    // Every triangle has a unique first, middle and last vertex in degeneracy order.
    auto triangles = [&](auto emit) {
        for (const auto& a : out) if (a.size()>1) {
            for (auto [v,id] : a) mark[v]=id;
            for (auto [v,uv] : a) for (auto [w,vw] : out[v])
                if (mark[w]!=-1) emit(uv,vw,mark[w]);
            for (auto [v,id] : a) { (void)id; mark[v]=-1; }
        }
    };
    const int m=static_cast<int>(edges.size());
    std::vector<int> support(m);
    triangles([&](int a,int b,int c) { ++support[a]; ++support[b]; ++support[c]; });
    const int high = m ? *std::max_element(support.begin(),support.end()) : 0;
    if (!high) return std::vector<int>(m,2);

    using Partners = std::pair<int,int>;
    std::vector<Partners> partner;
    std::vector<std::size_t> start(edges.size()+1);
    for (int i=0;i<m;++i) {
        if (static_cast<std::size_t>(support[i])>partner.max_size()-start[i])
            throw std::length_error("too many triangle incidences");
        start[i+1]=start[i]+static_cast<std::size_t>(support[i]);
    }
    partner.resize(start.back());
    {
        auto at=start;
        triangles([&](int a,int b,int c) {
            partner[at[a]++]={b,c}; partner[at[b]++]={a,c}; partner[at[c]++]={a,b};
        });
    }

    // The array order consists of buckets of nondecreasing (clamped) support.
    std::vector<int> first(static_cast<std::size_t>(high)+1),pos(m),order(m);
    for (int s : support) ++first[s];
    int prefix=0;
    for (int& count : first) { int size=count; count=prefix; prefix+=size; }
    {
        auto at=first;
        for (int e=0; e<m; ++e) { pos[e]=at[support[e]]++; order[pos[e]]=e; }
    }
    for (int i=0;i<m;++i) {
        const int e=order[i], level=support[e];
        pos[e]=-1;
        auto drop = [&](int a) {
            const int s=support[a];
            if (s<=level) return;
            const int dst=first[s]++, old=pos[a], b=order[dst];
            std::swap(order[old],order[dst]);
            pos[a]=dst; pos[b]=old;
            --support[a];
        };
        for (auto j=start[e]; j<start[e+1]; ++j) {
            const auto [a,b]=partner[j];
            if (pos[a]!=-1 && pos[b]!=-1) { drop(a); drop(b); }
        }
    }
    for (int& s:support) s+=2;
    return support;
}

} // namespace eez::fast
