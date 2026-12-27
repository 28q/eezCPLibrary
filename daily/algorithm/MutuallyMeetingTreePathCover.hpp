#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutuallyMeetingTreePathCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyMeetingTreePathCover.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::pair<int,int>>> mutually_meeting_tree_path_cover(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);std::vector<int> leaves;int hub=-1;
    for(int v=0;v<t.n;++v){auto deg=t.child[v].size()+(p[v]>=0);if(deg==1)leaves.push_back(v);
        if(deg>=3){if(hub>=0)return std::nullopt;hub=v;}}
    std::vector<std::pair<int,int>> result;
    if(hub<0){if(!leaves.empty())result.emplace_back(leaves[0],leaves[1]);}
    else for(int v:leaves)result.emplace_back(hub,v);
    return result;
}
} // namespace eez::daily
