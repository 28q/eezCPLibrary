#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalAirportPortNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalAirportPortNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <tuple>

namespace eez::daily {
struct FacilityBridge{int u,v;std::uint32_t cost;};
inline std::uint64_t optional_terminal_network(std::span<const std::uint32_t>air,std::span<const std::uint32_t>sea,std::span<const FacilityBridge>roads){
    using namespace transport_detail;int n=size(air.size());check(air.size()==sea.size()&&n<=std::numeric_limits<int>::max()-2);
    struct E{std::uint32_t cost;int a,b,bit;};std::vector<E>e;for(auto [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);e.push_back({w,a,b,0});}
    if(n<=1)return 0;
    for(int i=0;i<n;++i){e.push_back({air[i],i,n,1});e.push_back({sea[i],i,n+1,2});}
    std::sort(e.begin(),e.end(),[](auto a,auto b){return a.cost<b.cost;});U best=std::numeric_limits<U>::max();
    for(int mask=0;mask<4;++mask){UnionFind ds(n+2);int used=0;U total=0;for(auto z:e)if((z.bit&mask)==z.bit&&ds.merge(z.a,z.b)){++used;total+=z.cost;}
        if(used==n-1+bool(mask&1)+bool(mask&2))best=std::min(best,total);}
    return best;
}
} // namespace eez::daily
