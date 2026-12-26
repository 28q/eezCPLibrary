#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestedPasturePlacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestedPasturePlacement.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <utility>

namespace eez::daily {
inline std::uint64_t contested_pasture_placement(std::vector<std::pair<std::int32_t,std::uint32_t>> patches,
                                                 std::vector<std::int32_t> rivals, std::size_t k) {
    using transport_detail::U; using transport_detail::add;
    std::sort(patches.begin(),patches.end()); std::sort(rivals.begin(),rivals.end());
    rivals.erase(std::unique(rivals.begin(),rivals.end()),rivals.end());
    if(!k) return 0;
    std::vector<U> gain; std::size_t p=0; U group=0;
    if(rivals.empty()){for(auto [x,w]:patches){(void)x;group=add(group,w);}return group;}
    while(p<patches.size()&&patches[p].first<rivals.front()) group=add(group,patches[p++].second);
    gain.push_back(group);
    for(std::size_t j=0;j+1<rivals.size();++j){
        while(p<patches.size()&&patches[p].first==rivals[j]) ++p;
        std::size_t start=p; U best=0,sum=0,total=0;
        while(p<patches.size()&&patches[p].first<rivals[j+1]){
            sum=add(sum,patches[p].second);total=add(total,patches[p].second);
            while(2*(std::int64_t(patches[p].first)-patches[start].first)>=std::int64_t(rivals[j+1])-rivals[j])
                sum-=patches[start++].second;
            best=std::max(best,sum);++p;
        }
        gain.push_back(best);gain.push_back(total-best);
    }
    group=0; while(p<patches.size()){if(patches[p].first!=rivals.back()) group=add(group,patches[p].second);++p;}
    gain.push_back(group);std::sort(gain.begin(),gain.end(),std::greater<U>{});U ans=0;
    for(std::size_t i=0;i<std::min(k,gain.size());++i) ans=add(ans,gain[i]);
    return ans;
}
} // namespace eez::daily
