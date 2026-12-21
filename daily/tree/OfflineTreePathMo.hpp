#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathMo.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathMo.hpp.html
#include "TreePathLift.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// answer(id,connected) sees exactly the vertex set of the path, or the empty set.
// add(v) and remove(v) act on an initially empty set; the final set is empty.
template<class Add,class Remove,class Answer>
void run_offline_tree_path_mo(int n,std::span<const std::pair<int,int>> edges,
                              std::span<const std::pair<int,int>> query,
                              Add add,Remove remove,Answer answer) {
    using Id=std::size_t;
    auto one=[](char,char) { return char(0); };
    using Lift=TreePathLift<char,decltype(one)>;
    std::vector<typename Lift::Edge> lift;
    lift.reserve(edges.size());
    for (auto [u,v]:edges) lift.push_back({u,v,0,0});
    const Lift tree(n,lift,0,one);
    std::vector<std::vector<int>> g(n);
    for (auto [u,v]:edges) { g[u].push_back(v); g[v].push_back(u); }
    std::vector<Id> enter(n),exit(n);
    std::vector<int> euler;
    struct Frame { int u,p; Id i; };
    std::vector<Frame> stack;
    const auto push=[&](int u,int p) {
        enter[u]=euler.size(); euler.push_back(u); stack.push_back({u,p,0});
    };
    for (int s=0;s<n;++s) if (tree.root(s)==s) {
        push(s,-1);
        while (!stack.empty()) {
            auto& frame=stack.back();
            const int u=frame.u;
            if (frame.i==g[u].size()) { exit[u]=euler.size(); euler.push_back(u); stack.pop_back(); }
            else {
                const int v=g[u][frame.i++];
                if (v!=frame.p) push(v,u);
            }
        }
    }
    struct Interval { Id l,r,id; int extra; };
    std::vector<Interval> qs;
    std::vector<Id> disconnected;
    for (Id i=0;i<query.size();++i) {
        auto [u,v]=query[i];
        const int w=tree.lca(u,v);
        if (w<0) { disconnected.push_back(i); continue; }
        if (enter[u]>enter[v]) std::swap(u,v);
        if (u==w) qs.push_back({enter[u],enter[v]+1,i,-1});
        else qs.push_back({exit[u],enter[v]+1,i,w});
    }
    for (Id id:disconnected) answer(id,false);
    const Id block=std::max<Id>(1,static_cast<Id>(std::sqrt(static_cast<double>(euler.size()))));
    std::sort(qs.begin(),qs.end(),[&](const auto& a,const auto& b){
        const Id x=a.l/block,y=b.l/block;
        if (x!=y) return x<y;
        return x%2 ? a.r>b.r : a.r<b.r;
    });
    std::vector<bool> active(n);
    auto flip=[&](int v) {
        if (active[v]) remove(v); else add(v);
        active[v]=!active[v];
    };
    Id l=0,r=0;
    for (auto [a,b,id,extra]:qs) {
        while (l>a) flip(euler[--l]);
        while (r<b) flip(euler[r++]);
        while (l<a) flip(euler[l++]);
        while (r>b) flip(euler[--r]);
        if (extra!=-1) flip(extra);
        answer(id,true);
        if (extra!=-1) flip(extra);
    }
    while (l<r) flip(euler[l++]);
}
}  // namespace eez::daily
