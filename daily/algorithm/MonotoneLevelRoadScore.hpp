#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneLevelRoadScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLevelRoadScore.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <algorithm>
#include <numeric>
#include <utility>

namespace eez::daily {
inline int monotone_level_road_score(const std::vector<std::int64_t>& level,const std::vector<std::pair<int,int>>& edges,int start,int goal){
    using namespace transport_detail;int n=size(level.size());check(start>=0 && start<n && goal>=0 && goal<n);UnionFind uf(n);
    for(auto [a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);if(level[a]==level[b])uf.merge(a,b);}
    std::vector<std::vector<int>> up(n);for(auto [a,b]:edges){if(level[a]==level[b])continue;
        if(level[a]>level[b])std::swap(a,b);
        up[uf.leader(a)].push_back(uf.leader(b));}
    std::vector<int> order(n),dp(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int a,int b){return level[a]<level[b];});
    dp[uf.leader(start)]=1;for(int a:order)if(dp[a])for(int b:up[a])dp[b]=std::max(dp[b],dp[a]+1);
    return dp[uf.leader(goal)];
}
} // namespace eez::daily
