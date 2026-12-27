#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularOneTimePrizeWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularOneTimePrizeWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct CircularOneTimePrizeWalk {
    using I=std::int64_t; using Stop=std::pair<I,std::uint32_t>;
    static I solve(I circumference,std::span<const Stop> stops){
        using namespace transport_detail;const int n=size(stops.size());check(circumference>0&&circumference<=std::numeric_limits<I>::max()/2);
        I prev=0;for(auto[x,v]:stops){(void)v;check(prev<x&&x<circumference);prev=x;}
        I best=0;for(bool rev:{false,true}){auto at=[&](int i){auto[x,v]=stops[rev?n-1-i:i];return Stop{rev?circumference-x:x,v};};
            std::vector<I> other(stops.size()+1);I total=0;
            for(int i=n;i-->0;){auto[x,v]=at(i);total+=v;other[i]=std::max(other[i+1],total-(circumference-x));}
            best=std::max(best,other[0]);total=0;
            for(int i=0;i<n;++i){auto[x,v]=at(i);total+=v;best=std::max(best,total-2*x+other[i+1]);}
        }
        return best;
    }
};
} // namespace eez::daily
