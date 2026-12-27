#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimaxRouteMissingRoadNumber.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimaxRouteMissingRoadNumber.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<int,std::vector<int>> minimax_route_missing_road_number(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);std::vector<int> label(t.n,-1);int next=0;
    for(int v=0;v<t.n;++v)if(t.child[v].size()+(p[v]>=0)>=3){
        if(p[v]>=0)label[v]=next++;
        for(int u:t.child[v]){if(next==3)break;label[u]=next++;}
        break;
    }
    const int worst=next==3?2:t.n-1;for(int v=0;v<t.n;++v)if(v!=t.root && label[v]==-1)label[v]=next++;
    return {worst,std::move(label)};
}
} // namespace eez::daily
