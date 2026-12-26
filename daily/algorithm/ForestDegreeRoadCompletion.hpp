#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestDegreeRoadCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForestDegreeRoadCompletion.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::pair<int,int>>> complete_road_forest(std::span<const int> degree,std::span<const std::pair<int,int>> roads){
    using namespace transport_detail;int n=size(degree.size());check(n>0);
    std::vector<int>d(degree.begin(),degree.end());std::int64_t sum=0;
    for(int x:d){check(x>=0);sum+=x;}
    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);
    if(sum!=2LL*(n-1)||roads.size()>std::size_t(n-1))return {};
    UnionFind uf(n);for(auto [u,v]:roads){if(!uf.merge(u,v)||--d[u]<0||--d[v]<0)return {};}
    std::vector<std::pair<int,int>> ans;if(uf.component_count()==1)return ans;
    std::vector<std::vector<int>>stubs(n);for(int v=0;v<n;++v)stubs[uf.leader(v)].insert(stubs[uf.leader(v)].end(),d[v],v);
    std::vector<int> one,many;for(int i=0;i<n;++i)if(uf.leader(i)==i){
        if(stubs[i].empty())return {};
        (stubs[i].size()==1?one:many).push_back(i);}
    auto take=[&](int i){int v=stubs[i].back();stubs[i].pop_back();return v;};
    while(!many.empty()){int u=one.back(),v=many.back();one.pop_back();ans.emplace_back(take(u),take(v));
        if(stubs[v].size()==1){many.pop_back();one.push_back(v);}}
    ans.emplace_back(take(one[0]),take(one[1]));return ans;
}
} // namespace eez::daily
