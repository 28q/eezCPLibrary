#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp.html
#include "detail/TransportTreeHops.hpp"
#include <array>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<int,std::array<int,3>>> three_terminal_longest_road_union(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);if(t.n<3)return std::nullopt;int a=tree_hops(t,p,t.root).order.back();
    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int c=-1;std::int64_t longest=-1;
    for(int v=0;v<t.n;++v)if(v!=a && v!=b){auto union_length=(std::int64_t(da.distance[v])+db.distance[v]+da.distance[b])/2;
        if(union_length>longest){longest=union_length;c=v;}}
    return std::pair{static_cast<int>(longest),std::array<int,3>{a,b,c}};
}
} // namespace eez::daily
