#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDanceStage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDanceStage.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>

namespace eez::daily {
inline std::optional<int> minimum_dance_stage(std::span<const std::uint32_t> d,std::uint64_t deadline) {
    int n=transport_detail::size(d.size());
    if(!n)return 0;
    for(auto x:d)if(x>deadline)return {};
    auto ok=[&](int k){
        std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>> q;
        for(auto x:d){
            std::uint64_t t=0;
            if(static_cast<int>(q.size())==k){t=q.top();q.pop();}
            if(x>deadline-t)return false;
            q.push(t+x);
        }
        return true;
    };
    int l=1,r=n;
    while(l<r){int m=l+(r-l)/2;if(ok(m))r=m;else l=m+1;}
    return l;
}
} // namespace eez::daily
