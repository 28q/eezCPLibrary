#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCircularRelayTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCircularRelayTimes.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::uint64_t> first_circular_relay_times(std::span<const std::uint64_t>delivery,std::span<const std::uint64_t>forward){
    using namespace transport_detail;check(delivery.size()==forward.size());std::vector<U>d(delivery.begin(),delivery.end());
    for(int pass=0;pass<2;++pass)for(std::size_t i=0;i<d.size();++i){auto j=i+1==d.size()?0:i+1;
        if(d[i]<=std::numeric_limits<U>::max()-forward[i])d[j]=std::min(d[j],d[i]+forward[i]);}
    return d;
}
} // namespace eez::daily
