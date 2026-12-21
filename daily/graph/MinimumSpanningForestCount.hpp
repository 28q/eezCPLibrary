#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumSpanningForestCount.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumSpanningForestCount.hpp.html
#include "KruskalForest.hpp"
#include "../linear-algebra/FieldLinearSystem.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Field>
struct SpanningForestCount { Field count; int components; };

// Different input edge IDs distinguish forests; each component must be spanned.
template<class Field>
SpanningForestCount<Field> count_minimum_spanning_forests(int n,std::span<const KruskalEdge> edges) {
    using Size=std::size_t;
    if (n<0) throw std::invalid_argument("negative spanning forest size");
    for (const auto& e:edges)
        if (e.u<0 || e.v<0 || e.u>=n || e.v>=n) throw std::out_of_range("spanning forest vertex");
    std::vector<KruskalEdge> sorted(edges.begin(),edges.end());
    std::sort(sorted.begin(),sorted.end(),[](const auto& a,const auto& b){return a.weight<b.weight;});
    UnionFind global(n);
    Field count{1};
    std::vector<int> id(n,-1),roots;
    std::vector<std::pair<int,int>> local_edges;
    for (Size l=0,r;l<sorted.size();l=r) {
        for (r=l+1;r<sorted.size() && sorted[r].weight==sorted[l].weight;++r) {}
        if (r==l+1) { global.merge(sorted[l].u,sorted[l].v); continue; }
        roots.clear(); local_edges.clear();
        auto index=[&](int v) {
            if (id[v]<0) { id[v]=static_cast<int>(roots.size()); roots.push_back(v); }
            return id[v];
        };
        for (Size i=l;i<r;++i) {
            const int a=global.leader(sorted[i].u),b=global.leader(sorted[i].v);
            if (a!=b) local_edges.emplace_back(index(a),index(b));
        }
        UnionFind local(static_cast<std::uint32_t>(roots.size()));
        for (auto [a,b]:local_edges) local.merge(a,b);
        const auto groups=local.groups();
        std::vector<int> group_of(roots.size()),pos(roots.size());
        for (int g=0;g<static_cast<int>(groups.size());++g) {
            const auto& vs=groups[g];
            for (int j=0;j<static_cast<int>(vs.size());++j) { group_of[vs[j]]=g; pos[vs[j]]=j; }
        }
        std::vector<std::vector<std::pair<int,int>>> grouped(groups.size());
        for (auto [a,b]:local_edges) grouped[group_of[a]].emplace_back(pos[a],pos[b]);
        for (Size g=0;g<groups.size();++g) {
            const Size k=groups[g].size()-1;
            DenseMatrix<Field> lap(k,k);
            for (auto [a,b]:grouped[g]) {
                const Size u=a,v=b;
                if (u<k) lap(u,u)=lap(u,u)+Field{1};
                if (v<k) lap(v,v)=lap(v,v)+Field{1};
                if (u<k && v<k) { lap(u,v)=lap(u,v)-Field{1}; lap(v,u)=lap(v,u)-Field{1}; }
            }
            count=count * *field_rref(std::move(lap),k).determinant;
        }
        for (int v:roots) id[v]=-1;
        for (Size i=l;i<r;++i) global.merge(sorted[i].u,sorted[i].v);
    }
    return {count,static_cast<int>(global.component_count())};
}
}  // namespace eez::daily
