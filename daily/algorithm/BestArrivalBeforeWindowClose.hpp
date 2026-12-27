#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestArrivalBeforeWindowClose.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestArrivalBeforeWindowClose.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct WindowArrivalChoice{std::uint64_t wait,arrival,start;};
inline std::optional<WindowArrivalChoice> best_arrival_before_window_close(std::uint64_t open,std::uint64_t close,std::uint64_t service,const std::vector<std::uint64_t>& arrivals){
    using namespace transport_detail;check(open<=close && service>0 && std::is_sorted(arrivals.begin(),arrivals.end()));
    if(service>close-open)return std::nullopt;
    U latest=close-service,free=open,lo=0;std::optional<WindowArrivalChoice> best;
    auto gap=[&](U left,U right){right=std::min(right,latest);if(left>right || free>latest)return;
        U x=std::clamp(free,left,right),start=std::max(free,x);WindowArrivalChoice now{start-x,x,start};
        if(!best || now.wait<best->wait || (now.wait==best->wait && x<best->arrival))best=now;};
    for(std::size_t i=0;i<arrivals.size();){U t=arrivals[i];if(t>lo)gap(lo,t-1);if(t>latest)return best;
        do{U start=std::max(free,t);if(start>latest)return best;free=start+service;++i;}while(i<arrivals.size() && arrivals[i]==t);
        lo=t;}
    gap(lo,latest);return best;
}
} // namespace eez::daily
