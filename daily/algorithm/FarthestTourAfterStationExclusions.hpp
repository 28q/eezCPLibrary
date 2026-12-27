#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestTourAfterStationExclusions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestTourAfterStationExclusions.hpp.html
#include "detail/TransportRootIndex.hpp"
#include <array>
#include <utility>

namespace eez::daily {
class FarthestTourAfterStationExclusions {
    using End=std::pair<int,int>;transport_detail::RootIndex idx;std::size_t base=1;std::vector<End> tree;
    End combine(End a,End b)const{if(a.first<0)return b;if(b.first<0)return a;End best=a;int d=idx.distance(a.first,a.second);
        auto test=[&](int x,int y){int h=idx.distance(x,y);if(h>d){best={x,y};d=h;}};
        test(b.first,b.second);for(int x:{a.first,a.second})for(int y:{b.first,b.second})test(x,y);return best;}
    End range(int l,int r)const{End a{-1,-1};for(std::size_t x=base+l,y=base+r;x<y;x>>=1,y>>=1){
        if(x&1)a=combine(a,tree[x++]);
        if(y&1)a=combine(a,tree[--y]);}return a;}
public:
    struct Result{int distance,station;};
    explicit FarthestTourAfterStationExclusions(std::span<const int> p):idx(p){
        while(base<p.size())base*=2;
        tree.assign(2*base,{-1,-1});for(int i=0;i<idx.tree.n;++i)tree[base+i]={idx.po.at[i],idx.po.at[i]};
        for(std::size_t i=base;i-->1;)tree[i]=combine(tree[2*i],tree[2*i+1]);}
    Result query(int s,std::span<const int> blocked)const{
        using namespace transport_detail;int n=idx.tree.n,cut=-1;check(0<=s&&s<n);
        for(int u:blocked){check(0<=u&&u<n&&u!=s);if(idx.po.contains(u,s)&&(cut<0||idx.tree.depth[cut]<idx.tree.depth[u]))cut=u;}
        int root=cut<0?idx.tree.root:idx.jump(s,idx.tree.depth[s]-idx.tree.depth[cut]-1),lo=idx.po.first[root],hi=idx.po.past[root];
        std::vector<End> skip;for(int u:blocked)if(idx.po.contains(root,u))skip.emplace_back(idx.po.first[u],idx.po.past[u]);
        std::sort(skip.begin(),skip.end());End e{-1,-1};
        for(auto [a,b]:skip){if(a>lo)e=combine(e,range(lo,a));lo=std::max(lo,b);}
        if(lo<hi)e=combine(e,range(lo,hi));
        int x=idx.distance(s,e.first),y=idx.distance(s,e.second);return x>=y?Result{x,e.first}:Result{y,e.second};
    }
};
} // namespace eez::daily
