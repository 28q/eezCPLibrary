#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HitEveryRequestedTreeRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HitEveryRequestedTreeRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <utility>

namespace eez::daily {
inline std::uint64_t hit_every_requested_tree_route(const std::vector<int>& p,const std::vector<std::pair<int,int>>& paths){
    using namespace transport_detail;
    Tree t(p);if(t.n>64 || paths.size()>24)throw std::length_error("tree route counting bounds");
    std::vector<U> mask(t.n),req;int bit=0;
    for(int v:t.order)if(v!=t.root)mask[v]=mask[p[v]]|(U(1)<<bit++);
    for(auto [u,v]:paths){check(0<=u && u<t.n && 0<=v && v<t.n);req.push_back(mask[u]^mask[v]);}
    if(std::find(req.begin(),req.end(),U(0))!=req.end())return 0;
    U ans=0;auto rec=[&](auto&& self,std::size_t i,U used,bool neg)->void{
        if(i==req.size()){U ways=U(1)<<(t.n-1-std::popcount(used));if(neg)ans-=ways;else ans+=ways;return;}
        self(self,i+1,used,neg);self(self,i+1,used|req[i],!neg);
    };
    rec(rec,0,0,false);return ans;
}
} // namespace eez::daily
