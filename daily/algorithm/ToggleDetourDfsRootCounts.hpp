#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleDetourDfsRootCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleDetourDfsRootCounts.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/LazySegmentTree.hpp"
#include <functional>
#include <set>
#include <iterator>

namespace eez::daily {
inline std::vector<int> toggle_detour_dfs_root_counts(const std::vector<int>& p,const std::vector<std::pair<int,int>>& toggles){
    using namespace transport_detail;Tree t(p);Preorder e(t);size(toggles.size());using S=std::pair<int,int>;
    auto op=[](S a,S b){if(a.second==0)return b;if(b.second==0)return a;if(a.first!=b.first)return std::min(a,b);return S{a.first,a.second+b.second};};
    auto map=[](int d,S a){if(a.second)a.first+=d;return a;};std::plus<int> compose;
    LazySegmentTree<S,int,decltype(op),decltype(map),decltype(compose)> seg(std::vector<S>(t.n,{0,1}),{0,0},op,map,compose);
    std::set<std::pair<int,int>> active;std::vector<int> counts;
    for(auto [a,b]:toggles){check(a>=0 && a<t.n && b>=0 && b<t.n && a!=b && p[a]!=b && p[b]!=a);
        if(e.first[a]>e.first[b])std::swap(a,b);
        auto [it,added]=active.emplace(a,b);if(!added)active.erase(it);int delta=added?1:-1;
        if(!e.contains(a,b)){seg.apply(0,e.first[a],delta);seg.apply(e.past[a],e.first[b],delta);seg.apply(e.past[b],t.n,delta);}
        else{const auto& children=t.child[a];auto pos=std::upper_bound(children.begin(),children.end(),e.first[b],[&](int i,int c){return i<e.first[c];});
            int child=*std::prev(pos);seg.apply(e.first[child],e.first[b],delta);seg.apply(e.past[b],e.past[child],delta);}
        auto [level,count]=seg.all_fold();counts.push_back(level==0?count:0);}
    return counts;
}
} // namespace eez::daily
