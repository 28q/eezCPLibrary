#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatorySubsequenceRoadLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatorySubsequenceRoadLabels.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <utility>

namespace eez::daily {
inline std::vector<int> mandatory_road_prefix(std::span<const int>labels,std::span<const std::pair<int,int>>arcs,int s,std::span<const int>pattern){
    using namespace transport_detail;int n=size(labels.size()),k=size(pattern.size());check(s>=0&&s<n);
    std::vector<std::vector<int>>g(n);for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}
    std::vector<int>d(n,-1);std::deque<std::pair<int,int>>q;d[s]=k>0&&labels[s]==pattern[0];q.emplace_back(d[s],s);
    while(!q.empty()){auto [p,u]=q.front();q.pop_front();if(d[u]!=p)continue;
        for(int v:g[u]){bool inc=p<k&&labels[v]==pattern[p];int x=p+inc;
            if(d[v]<0||x<d[v]){d[v]=x;if(inc)q.emplace_back(x,v);else q.emplace_front(x,v);}}}
    return d;
}
} // namespace eez::daily
