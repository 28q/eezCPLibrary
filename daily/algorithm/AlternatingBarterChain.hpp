#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingBarterChain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingBarterChain.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <queue>
#include <utility>
#include <array>

namespace eez::daily {
struct BarterValue{std::uint32_t left,right;};
inline std::pair<std::vector<int>,std::vector<int>> alternating_barter_chains(std::span<const BarterValue> l,std::span<const BarterValue> r,std::uint32_t gap){
    using namespace transport_detail;int n=size(l.size()),m=size(r.size());check(n<=std::numeric_limits<int>::max()-m);
    std::array<std::set<std::pair<std::uint32_t,int>>,2> free;
    std::array<std::span<const BarterValue>,2> goods{l,r};std::array<std::vector<int>,2>d{std::vector<int>(n,-1),std::vector<int>(m,-1)};
    std::queue<std::pair<int,int>>q;for(int s=0;s<2;++s)for(int i=0;i<int(goods[s].size());++i){
        auto p=goods[s][i];auto v=s?p.left:p.right;if(!v){d[s][i]=1;q.emplace(s,i);}else free[s].emplace(v,i);}
    while(!q.empty()){auto [s,i]=q.front();q.pop();auto p=goods[s][i];auto upper=s?p.right:p.left;auto& bag=free[1-s];
        auto it=bag.lower_bound({upper>gap?upper-gap:0,-1});
        while(it!=bag.end()&&it->first<=upper){int j=it->second;it=bag.erase(it);d[1-s][j]=d[s][i]+1;q.emplace(1-s,j);}}
    return {std::move(d[0]),std::move(d[1])};
}
} // namespace eez::daily
