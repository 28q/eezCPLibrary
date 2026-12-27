#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTransferExitOnLine.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTransferExitOnLine.hpp.html
#include "detail/TransportTree.hpp"
#include <cstdlib>
#include <utility>

namespace eez::daily {
struct OneWayTransferExitOnLine {
    using I=std::int64_t;using Trip=std::pair<std::int32_t,std::int32_t>;struct Result{I total,exit;};
    static Result minimum(std::span<const Trip> trips){
        (void)transport_detail::size(trips.size());std::vector<std::pair<I,int>> events;I base=0;
        for(auto[a,b]:trips){I d=std::abs(I(a)-b),h=d-std::abs(I(a));base+=d;if(h>0){events.emplace_back(I(b)-h,1);events.emplace_back(b,-2);events.emplace_back(I(b)+h,1);}}
        std::sort(events.begin(),events.end());I pos=0,last=0,slope=0,value=0,best=0;for(auto[x,change]:events){value+=slope*(x-last);
            if(value>best){best=value;pos=x;}slope+=change;last=x;}
        return {base-best,pos};
    }
};
} // namespace eez::daily
