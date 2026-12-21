#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoWithUpdates.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TimedRange {
    int l,r;
    std::size_t time; // use the first 'time' assignments
};
template<class T>
struct MoPointAssignment { int index; T value; };

// State initially represents the empty range. Adds/removes get actions in
// their boundary order; replace is called only for an active index.
template<class T,class State>
void run_mo_with_updates(std::span<const T> initial,std::span<const MoPointAssignment<T>> changes,
                         std::span<const TimedRange> queries,State& state,int block_size=0) {
    if (!std::in_range<int>(initial.size())) throw std::length_error("Mo array length");
    const int n=static_cast<int>(initial.size());
    if (block_size<0) throw std::invalid_argument("Mo block size");
    if (!block_size) block_size=std::max(1,static_cast<int>(std::pow(n,2.0/3)));
    for (const auto& [i,value]:changes) {
        if (i<0 || i>=n) throw std::out_of_range("Mo update index");
    }
    for (auto [l,r,t]:queries)
        if (l<0 || l>r || r>n || t>changes.size()) throw std::out_of_range("Mo query");
    if (queries.empty()) return;
    std::vector<T> current(initial.begin(),initial.end()), old;
    old.reserve(changes.size());
    for (const auto& [i,value]:changes) {
        old.push_back(current[i]);
        current[i]=value;
    }
    std::copy(initial.begin(),initial.end(),current.begin());
    std::vector<std::size_t> order(queries.size());
    std::iota(order.begin(),order.end(),std::size_t{});
    std::sort(order.begin(),order.end(),[&](auto i,auto j) {
        const auto [l,r,t]=queries[i];
        const auto [a,b,s]=queries[j];
        const int x=l/block_size,y=r/block_size,u=a/block_size,v=b/block_size;
        if (x!=u) return x<u;
        if (y!=v) return x%2?y>v:y<v;
        return (x%2)!=(y%2)?t>s:t<s;
    });
    int l=0,r=0;
    std::size_t t=0;
    auto change=[&](std::size_t i,bool forward) {
        const auto& u=changes[i];
        const T from=current[u.index],to=forward?u.value:old[i];
        if (l<=u.index && u.index<r) state.replace(u.index,from,to);
        current[u.index]=to;
    };
    for (auto i:order) {
        const auto [a,b,s]=queries[i];
        while (t<s) change(t++,true);
        while (t>s) change(--t,false);
        while (a<l) { --l; state.add_left(l,T(current[l])); }
        while (r<b) { state.add_right(r,T(current[r])); ++r; }
        while (l<a) { state.remove_left(l,T(current[l])); ++l; }
        while (b<r) { --r; state.remove_right(r,T(current[r])); }
        state.answer(i);
    }
    while (l<r) { --r; state.remove_right(r,T(current[r])); }
}

} // namespace eez::daily
