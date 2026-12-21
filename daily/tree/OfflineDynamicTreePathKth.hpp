#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineDynamicTreePathKth.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/OfflineDynamicTreePathKth.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace eez::daily {

struct TreePathKthQuery { int u,v,k; };
template<class T> struct TreePathKthSet { int vertex; T key; };
template<class T> using TreePathKthOperation = std::variant<TreePathKthSet<T>,TreePathKthQuery>;

template<class T,class Less = std::less<T>>
std::vector<T> offline_dynamic_tree_path_kth(
    const std::vector<T>& initial,std::span<const std::pair<int,int>> edges,
    std::span<const TreePathKthOperation<std::type_identity_t<T>>> operations,Less less = {}) {
    using Id = std::size_t;
    using I = std::int64_t;
    constexpr auto bound = static_cast<Id>(std::numeric_limits<int>::max());
    if (initial.size() > bound) throw std::length_error("dynamic tree kth size");
    const HeavyLightDecomposition tree(static_cast<int>(initial.size()),edges);
    std::vector<T> keys = initial;
    for (const auto& op : operations)
        if (const auto* p = std::get_if<TreePathKthSet<T>>(&op)) keys.push_back(p->key);
    std::sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& a,const T& b) {
        return !less(a,b) && !less(b,a);
    }),keys.end());
    if (keys.size() > bound) throw std::length_error("dynamic tree kth key count");
    auto rank = [&](const T& x) {
        return static_cast<int>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());
    };

    struct Event {
        int a,b,c,arg;
        Id id;
        int delta;
        bool low = false;
    };
    std::vector<int> current(tree.size());
    std::vector<Event> events;
    std::vector<int> answer;
    auto update = [&](int v,int key,int delta) {
        const auto [l,r] = tree.subtree(v);
        events.push_back({l,r,0,key,0,delta});
    };
    for (int v = 0; v < tree.size(); ++v) {
        current[v] = rank(initial[v]);
        update(v,current[v],1);
    }
    for (const auto& op : operations) {
        if (const auto* p = std::get_if<TreePathKthSet<T>>(&op)) {
            if (p->vertex < 0 || p->vertex >= tree.size())
                throw std::out_of_range("dynamic tree kth update vertex");
            const int k = rank(p->key), old = current[p->vertex];
            if (k != old) {
                update(p->vertex,old,-1); update(p->vertex,k,1);
                current[p->vertex] = k;
            }
        } else {
            const auto [u,v,k] = std::get<TreePathKthQuery>(op);
            const int a = tree.lca(u,v), d = tree.depth(a);
            const int length = (tree.depth(u)-d)+(tree.depth(v)-d)+1;
            if (k < 0 || k >= length) throw std::out_of_range("dynamic tree kth rank");
            events.push_back({tree.position(u),tree.position(v),tree.position(a),k,answer.size(),0});
            answer.push_back(0);
        }
    }
    if (answer.empty()) return {};
    FenwickTree<I> bit(static_cast<Id>(tree.size())+1);
    std::vector<int> active(tree.size());
    std::vector<Event> scratch(events.size());
    auto apply = [&](const Event& x,int delta) {
        bit.add(x.a,delta);
        bit.add(x.b,-delta);
        active[x.a] += delta;
    };
    auto solve = [&](auto&& self,int l,int r,Id begin,Id end,Id queries) -> void {
        if (!queries) return;
        if (r-l == 1) {
            for (Id p = begin; p < end; ++p) if (!events[p].delta) answer[events[p].id] = l;
            return;
        }
        const int mid = l+(r-l)/2;
        Id left = 0,left_queries = 0;
        for (Id p = begin; p < end; ++p) {
            auto& x = events[p];
            if (x.delta) {
                x.low = x.arg < mid;
                if (x.low) apply(x,x.delta);
            } else {
                const I count = bit.prefix_sum(x.a+1)+bit.prefix_sum(x.b+1)-
                                2*bit.prefix_sum(x.c+1)+active[x.c];
                x.low = x.arg < count;
                if (x.low) ++left_queries;
                else x.arg -= static_cast<int>(count);
            }
            left += x.low;
        }
        Id i = begin,j = begin+left;
        for (Id p = begin; p < end; ++p) {
            const auto& x = events[p];
            if (x.low) {
                if (x.delta) apply(x,-x.delta);
                scratch[i++] = x;
            } else scratch[j++] = x;
        }
        std::copy(scratch.data()+begin,scratch.data()+end,events.data()+begin);
        self(self,l,mid,begin,begin+left,left_queries);
        self(self,mid,r,begin+left,end,queries-left_queries);
    };
    solve(solve,0,static_cast<int>(keys.size()),0,events.size(),answer.size());
    std::vector<T> result;
    result.reserve(answer.size());
    for (int k : answer) result.push_back(keys[k]);
    return result;
}

} // namespace eez::daily
