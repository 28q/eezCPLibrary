#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedBarnExitMeetings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedBarnExitMeetings.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct BarnWalker {std::uint32_t position,weight;int direction;};
struct BarnMeetingResult {std::uint32_t time;std::uint64_t meetings;};
inline BarnMeetingResult weighted_barn_exit_meetings(std::uint32_t length,std::vector<BarnWalker> cows) {
    using namespace transport_detail;
    std::sort(cows.begin(),cows.end(),[](auto a,auto b){return a.position<b.position;});
    std::vector<std::pair<std::uint32_t,int>> event; U total=0;std::vector<std::uint32_t> right;
    for(std::size_t i=0;i<cows.size();++i){auto [x,w,d]=cows[i];check(w>0&&x>0&&x<length&&(d==1||d==-1)&&(!i||cows[i-1].position!=x));
        event.emplace_back(d<0?x:length-x,d);total=add(total,w);if(d>0)right.push_back(x);}
    std::sort(event.begin(),event.end());std::size_t a=0,b=cows.size();U gone=0;std::uint32_t t=0;
    for(auto [when,d]:event){gone=add(gone,d<0?cows[a++].weight:cows[--b].weight);
        if(gone>=total/2+total%2){t=when;break;}}
    U pairs=0;for(auto [x,w,d]:cows){(void)w;if(d>0)continue;
        U radius=U(t)*2;auto lo=std::lower_bound(right.begin(),right.end(),x>radius?U(x)-radius:0);
        pairs=add(pairs,static_cast<U>(std::lower_bound(right.begin(),right.end(),x)-lo));}
    return {t,pairs};
}
} // namespace eez::daily
