#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteDegreeRealization.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteDegreeRealization.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

inline bool bipartite_degrees_feasible(std::span<const int> left,std::span<const int> right) {
    using Id=std::size_t;
    if(left.size()>Id(std::numeric_limits<int>::max()) || right.size()>Id(std::numeric_limits<int>::max()))
        throw std::length_error("bipartite degree sequence size");
    std::vector<Id> left_count(right.size()+1),right_count(left.size()+1);
    std::uint64_t sum_left=0,sum_right=0;
    for(int d:left) {
        if(d<0 || Id(d)>right.size()) return false;
        ++left_count[d];sum_left+=d;
    }
    for(int d:right) {
        if(d<0 || Id(d)>left.size()) return false;
        ++right_count[d];sum_right+=d;
    }
    if(sum_left!=sum_right) return false;
    // Sum of the largest k entries on the left versus sum of min(k, right[j]).
    Id k=0,remaining=right.size();
    std::uint64_t required=0,available=0;
    for(Id d=left_count.size();d-->0;) for(Id i=0;i<left_count[d];++i) {
        remaining-=right_count[k++];available+=remaining;required+=d;
        if(required>available) return false;
    }
    return true;
}

inline std::optional<std::vector<std::pair<int,int>>> realize_bipartite_degrees(
    std::span<const int> left,std::span<const int> right) {
    if(!bipartite_degrees_feasible(left,right)) return std::nullopt;
    using Entry=std::pair<int,int>;
    std::vector<Entry> order,chosen,edges;
    for(int i=0;i<static_cast<int>(left.size());++i) if(left[i]) order.emplace_back(left[i],i);
    std::sort(order.rbegin(),order.rend());
    std::priority_queue<Entry> heap;
    for(int j=0;j<static_cast<int>(right.size());++j) if(right[j]) heap.emplace(right[j],j);
    // Delayed reinsertion prevents parallel edges from the same left vertex.
    for(auto [degree,u]:order) {
        chosen.clear();
        for(int k=0;k<degree;++k) {
            auto [d,v]=heap.top();heap.pop();
            edges.emplace_back(u,v);
            if(d>1) chosen.emplace_back(d-1,v);
        }
        for(auto e:chosen) heap.push(e);
    }
    return edges;
}

}  // namespace eez::daily
