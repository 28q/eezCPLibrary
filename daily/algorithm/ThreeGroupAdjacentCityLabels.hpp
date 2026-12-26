#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<int>> three_group_adjacent_city_labels(int n,const std::vector<std::pair<int,int>>&roads,std::array<int,3>counts){
    using namespace transport_detail;check(n>=0&&counts[0]>=0&&counts[1]>=0&&counts[2]>=0&&std::int64_t(counts[0])+counts[1]+counts[2]==n);
    std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}
    std::vector<int>side(n,-1);std::vector<std::array<std::vector<int>,2>>parts;std::vector<int>small,diff;int base=0;
    for(int s=0;s<n;++s)if(side[s]<0){std::array<std::vector<int>,2>part;std::vector<int>q{s};side[s]=0;
        for(std::size_t i=0;i<q.size();++i){int u=q[i];part[side[u]].push_back(u);for(int v:g[u]){if(side[v]<0){side[v]=1-side[u];q.push_back(v);}
                else if(side[v]==side[u])return std::nullopt;}}
        int sm=part[1].size()<part[0].size();int d=size(part[1-sm].size())-size(part[sm].size());base+=size(part[sm].size());
        small.push_back(sm);diff.push_back(d);parts.push_back(std::move(part));}
    int target=counts[1]-base;if(target<0)return std::nullopt;
    std::vector<int>take(std::size_t(target)+1,-1);take[0]=-2;for(int i=0;i<size(parts.size());++i)if(diff[i]>0){
        for(int v=target;v>=diff[i];--v)if(take[v]==-1&&take[v-diff[i]]!=-1)take[v]=i;}
    if(take[target]==-1)return std::nullopt;
    while(target){int i=take[target];small[i]^=1;target-=diff[i];}
    std::vector<int>labels(n,3);int ones=counts[0];for(std::size_t i=0;i<parts.size();++i){for(int u:parts[i][small[i]])labels[u]=2;
        for(int u:parts[i][1-small[i]])if(ones){labels[u]=1;--ones;}}
    return labels;
}
} // namespace eez::daily
