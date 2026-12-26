#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExpressManhattanTrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExpressManhattanTrip.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct ExpressPoint{std::int32_t x,y;};struct ExpressRoad{ExpressPoint from,to;std::uint32_t cost;};
inline std::uint64_t sparse_express_fare(ExpressPoint start,ExpressPoint finish,std::span<const ExpressRoad>roads){
    using namespace transport_detail;int m=size(roads.size());auto gap=[](std::int32_t a,std::int32_t b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};
    auto walk=[&](ExpressPoint x,ExpressPoint y){return gap(x.x,y.x)+gap(x.y,y.y);};
    U ans=walk(start,finish);std::vector<U>d(m);std::vector<bool>used(m);
    for(int i=0;i<m;++i)d[i]=walk(start,roads[i].from)+roads[i].cost;
    for(int rep=0;rep<m;++rep){int u=-1;for(int i=0;i<m;++i)if(!used[i]&&(u<0||d[i]<d[u]))u=i;
        if(d[u]>=ans)break;
        used[u]=true;auto p=roads[u].to;ans=std::min(ans,d[u]+walk(p,finish));
        for(int i=0;i<m;++i)if(!used[i])d[i]=std::min(d[i],d[u]+walk(p,roads[i].from)+roads[i].cost);}
    return ans;
}
} // namespace eez::daily
