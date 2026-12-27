#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadClosuresAndPrizeCollection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadClosuresAndPrizeCollection.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include "../data-structure/SegmentTree.hpp"
#include <array>
#include <optional>
#include <numeric>
#include <utility>

namespace eez::daily {
struct RoadClosuresAndPrizeCollection {
    enum class Kind{close,collect};struct Event{Kind kind;int id;};struct Prize{std::uint32_t value;int station;};
    static std::vector<std::optional<Prize>> solve(std::span<const std::uint32_t> value,std::span<const std::pair<int,int>> edges,std::span<const Event> events){
        using namespace transport_detail;int n=size(value.size()),m=size(edges.size()),q=size(events.size());check(n<=std::numeric_limits<int>::max()/2);
        std::vector<char> closed(m);for(auto [u,v]:edges)check(0<=u&&u<n&&0<=v&&v<n);
        for(auto [op,id]:events){if(op==Kind::close){check(0<=id&&id<m&&!closed[id]);closed[id]=1;}
            else check(op==Kind::collect&&0<=id&&id<n);}
        std::vector<std::array<int,2>> child(n,{-1,-1});std::vector<int> top(n),node(q,-1);
        std::iota(top.begin(),top.end(),0);UnionFind d(n);
        auto join=[&](int id){auto [u,v]=edges[id];u=d.leader(u);v=d.leader(v);if(u==v)return;
            int w=size(child.size());child.push_back({top[u],top[v]});d.merge(u,v);top[d.leader(u)]=w;};
        for(int i=0;i<m;++i)if(!closed[i])join(i);
        for(int i=q;i-->0;){auto [op,id]=events[i];if(op==Kind::close)join(id);else node[i]=top[d.leader(id)];}
        std::vector<int> lo(child.size()),hi(child.size()),at;
        for(int s=0;s<n;++s)if(d.leader(s)==s){std::vector<std::pair<int,bool>> st{{top[s],false}};
            while(!st.empty()){auto [u,exit]=st.back();st.pop_back();if(exit){hi[u]=size(at.size());continue;}
                lo[u]=size(at.size());st.emplace_back(u,true);if(u<n)at.push_back(u);
                else{st.emplace_back(child[u][1],false);st.emplace_back(child[u][0],false);}
            }}
        using P=std::pair<long long,int>;auto maxp=[](P a,P b){return std::max(a,b);};const P none{-1,0};std::vector<P> base;
        for(int u:at)base.emplace_back(value[u],-u);
        SegmentTree<P,decltype(maxp)> tree(std::move(base),none,maxp);std::vector<std::optional<Prize>> ans;
        for(int u:node)if(u>=0){auto [x,k]=tree.fold(lo[u],hi[u]);if(x<0)ans.emplace_back();else{
            ans.emplace_back(Prize{static_cast<std::uint32_t>(x),-k});tree.set(lo[-k],none);}}
        return ans;
    }
};
} // namespace eez::daily
