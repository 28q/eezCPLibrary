#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingRoadShortcutStream.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingRoadShortcutStream.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
inline std::vector<int> noncrossing_road_shortcut_stream(int n,const std::vector<std::pair<int,int>>& requests){
    using namespace transport_detail;check(n>0);auto sorted=requests;for(auto [l,r]:sorted)check(l>=0 && l<r && r<n);
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.first!=b.first?a.first<b.first:a.second>b.second;});std::vector<int> ends;
    for(auto[l,r]:sorted){while(!ends.empty() && ends.back()<=l)ends.pop_back();check(ends.empty() || r<=ends.back());ends.push_back(r);}
    std::vector<int> next(n),d;for(int i=0;i<n;++i)next[i]=(i==n-1?-1:i+1);int dist=n-1;
    for(auto [l,r]:requests){if(next[l]>=0 && next[l]<r){int u=next[l];while(u<r){int v=next[u];next[u]=-1;--dist;u=v;}next[l]=r;}d.push_back(dist);}
    return d;
}
} // namespace eez::daily
