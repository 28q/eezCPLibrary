#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ProductShortestPath.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ProductShortestPath.hpp.html
#include "../data-structure/IndexedPriorityQueue.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ProductPathArc { int to; std::int64_t weight; int label; };
struct ProductPath {
    std::int64_t distance;
    std::vector<int> vertices,states;
    std::vector<std::size_t> edge_slots;  // Local adjacency index at each departure.
};

// transition(state,label) returns a state in [0,state_count), or -1 to forbid an arc.
template<class Transition,class Accept>
std::optional<ProductPath> product_shortest_path(
    const std::vector<std::vector<ProductPathArc>>& graph,int state_count,
    int source,int initial,int target,Transition transition,Accept accept) {
    using Id=std::size_t;
    using W=std::int64_t;
    if (state_count<=0 || initial<0 || initial>=state_count) throw std::invalid_argument("product path state");
    const auto check=[&](int v) {
        if (v<0 || static_cast<Id>(v)>=graph.size()) throw std::out_of_range("product path vertex");
    };
    check(source); check(target);
    for (const auto& adj:graph) for (auto [v,w,label]:adj) {
        (void)label; check(v);
        if (w<0) throw std::invalid_argument("negative product path edge");
    }
    const Id k=static_cast<Id>(state_count);
    if (graph.size()>std::vector<Id>{}.max_size()/k ||
        graph.size()>std::vector<W>{}.max_size()/k)
        throw std::length_error("product graph too large");
    const Id total=graph.size()*k, start=static_cast<Id>(source)*k+initial;
    std::vector<Id> prev(total,total),slot(total);
    std::vector<W> dist(total);
    std::vector<bool> reached(total);
    IndexedPriorityQueue<W> queue(total);
    reached[start]=true; queue.set(start,0);
    while (!queue.empty()) {
        const auto [id,d]=queue.pop();
        const auto u=id/k;
        const auto state=static_cast<int>(id%k);
        if (u==static_cast<Id>(target) && accept(state)) {
            ProductPath out{d,{},{},{}};
            for (Id x=id;;x=prev[x]) {
                // Appended vertices were all provided as int endpoints of input arcs.
                out.vertices.push_back(static_cast<int>(x/k));
                out.states.push_back(static_cast<int>(x%k));
                if (x==start) break;
                out.edge_slots.push_back(slot[x]);
            }
            std::reverse(out.vertices.begin(),out.vertices.end());
            std::reverse(out.states.begin(),out.states.end());
            std::reverse(out.edge_slots.begin(),out.edge_slots.end());
            return out;
        }
        for (Id i=0;i<graph[u].size();++i) {
            const auto [v,w,label]=graph[u][i];
            const int to=transition(state,label);
            if (to==-1) continue;
            if (to<0 || to>=state_count) throw std::out_of_range("product transition state");
            if (w>std::numeric_limits<W>::max()-d) continue;
            const Id next=static_cast<Id>(v)*k+to;
            if (!reached[next] || d+w<dist[next]) {
                reached[next]=true; dist[next]=d+w; prev[next]=id; slot[next]=i; queue.set(next,d+w);
            }
        }
    }
    return std::nullopt;
}
}  // namespace eez::daily
