#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateSectionAccelerations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LateSectionAccelerations.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>

namespace eez::daily {
struct LateSectionAccelerations {
    using U=std::uint64_t;
    static U twice_time(std::span<const std::uint32_t> a,U unlock,std::size_t limit){
        using namespace transport_detail;(void)size(a.size());U base=0;std::vector<U> gains;for(auto d:a){U end=add(base,2*U(d));
            if(end>unlock)gains.push_back(end-std::max(base,unlock));
            base=end;}
        std::sort(gains.begin(),gains.end(),std::greater<U>{});U save=0;for(std::size_t i=0;i<std::min(limit,gains.size());++i)save+=gains[i];
        return add(base,base-save);
    }
};
} // namespace eez::daily
