#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcaveFareReassignmentLoss.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConcaveFareReassignmentLoss.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
struct ConcaveFareReassignmentLoss {
    using I=std::int64_t;struct Group{int from,to;std::uint32_t count;};
    static int loss(int n,std::span<const Group> groups,int mod=1000002013){
        using namespace transport_detail;check(n>0&&mod>0);(void)size(groups.size());
        auto fare=[&](int d){return (I(n)*d-I(d)*(d-1)/2)%mod;};
        std::vector<std::tuple<int,int,std::uint32_t>> events;I ans=0;
        for(auto[a,b,c]:groups){check(0<=a&&a<b&&b<n);if(c){events.emplace_back(a,0,c);events.emplace_back(b,1,c);ans=(ans+fare(b-a)*(c%std::uint32_t(mod)))%mod;}}
        std::sort(events.begin(),events.end());std::vector<std::pair<int,std::uint32_t>> open;
        for(auto[x,close,c]:events){if(!close){open.emplace_back(x,c);continue;}while(c){auto &[a,k]=open.back();auto z=std::min(k,c);
                ans=(ans-fare(x-a)*(z%std::uint32_t(mod)))%mod;c-=z;k-=z;if(k==0)open.pop_back();}}
        return int((ans+mod)%mod);
    }
};
} // namespace eez::daily
