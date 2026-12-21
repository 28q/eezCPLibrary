#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCostDisjointPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCostDisjointPaths.hpp.html
#include "DisjointDirectedPaths.hpp"
#include "MinCostFlow.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CostedDisjointArc { int from,to; std::int64_t cost; };
struct MinimumCostDisjointPaths { std::int64_t cost; std::vector<DisjointPath> paths; };

inline std::optional<MinimumCostDisjointPaths> minimum_cost_disjoint_paths(
    int n,std::span<const CostedDisjointArc> arcs,int source,int target,int count,
    PathDisjointness mode=PathDisjointness::edge) {
    using Id=std::size_t;
    using I=std::int64_t;
    constexpr I limit=std::numeric_limits<I>::max()/8;
    if(n<0 || count<0 || source==target) throw std::invalid_argument("invalid disjoint route request");
    auto check=[&](int v){if(v<0 || v>=n) throw std::out_of_range("disjoint route endpoint");};
    check(source);check(target);
    I total=0;
    for(auto [u,v,c]:arcs) {
        check(u);check(v);
        if(c<0) throw std::invalid_argument("negative disjoint route cost");
        if(c>limit-total) throw std::overflow_error("disjoint route cost sum");
        total+=c;
    }
    const bool split=mode==PathDisjointness::internal_vertex;
    if(split && n>std::numeric_limits<int>::max()/2) throw std::length_error("split route graph too large");
    if(!count) return MinimumCostDisjointPaths{0,{}};
    if(static_cast<Id>(count)>arcs.size()) return std::nullopt;

    auto in=[&](int v){return split?2*v:v;};
    auto out=[&](int v){return split?2*v+1:v;};
    MinCostFlow flow(split?2*n:n);
    if(split) for(int v=0;v<n;++v) if(v!=source && v!=target) flow.add_edge(in(v),out(v),1,0);
    constexpr Id nil=std::numeric_limits<Id>::max();
    std::vector<Id> index(arcs.size(),nil);
    for(Id i=0;i<arcs.size();++i) {
        const auto [u,v,c]=arcs[i];
        if(u!=v && v!=source && u!=target) index[i]=flow.add_edge(out(u),in(v),1,c);
    }
    const auto optimum=flow.flow(out(source),in(target),count);
    if(optimum.flow!=count) return std::nullopt;
    std::vector<std::vector<Id>> used(n);
    std::vector<bool> available(arcs.size()),seen(n);
    for(Id i=0;i<arcs.size();++i) if(index[i]!=nil && flow.edge(index[i]).flow) {
        available[i]=true;used[arcs[i].from].push_back(i);
    }
    std::vector<int> queue;
    std::vector<Id> predecessor(n);
    MinimumCostDisjointPaths answer{0,{}};
    answer.paths.reserve(count);
    for(int i=0;i<count;++i) {
        std::fill(seen.begin(),seen.end(),false);
        queue.assign(1,source);seen[source]=true;
        for(Id j=0;j<queue.size() && !seen[target];++j) for(Id e:used[queue[j]]) if(available[e]) {
            const int v=arcs[e].to;
            if(!seen[v]) {seen[v]=true;predecessor[v]=e;queue.push_back(v);}
        }
        if(!seen[target]) throw std::logic_error("disjoint route decomposition invariant");
        DisjointPath route;
        for(int v=target;v!=source;) {
            const Id e=predecessor[v];
            route.vertices.push_back(v);route.edge_ids.push_back(e);
            available[e]=false;answer.cost+=arcs[e].cost;v=arcs[e].from;
        }
        route.vertices.push_back(source);
        std::reverse(route.vertices.begin(),route.vertices.end());
        std::reverse(route.edge_ids.begin(),route.edge_ids.end());
        answer.paths.push_back(std::move(route));
    }
    if(answer.cost!=optimum.cost) throw std::logic_error("disjoint route cost witness invariant");
    return answer;
}

}  // namespace eez::daily
