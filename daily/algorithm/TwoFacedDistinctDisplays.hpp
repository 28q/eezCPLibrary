#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFacedDistinctDisplays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFacedDistinctDisplays.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::size_t two_faced_distinct_displays(std::span<const std::pair<std::int64_t,std::int64_t>> cards){
    std::map<std::int64_t,std::size_t> id;for(auto [a,b]:cards){id.emplace(a,0);id.emplace(b,0);}std::size_t n=0;for(auto&kv:id)kv.second=n++;
    std::vector<std::size_t> parent(n),size(n,1),edges(n);std::iota(parent.begin(),parent.end(),std::size_t(0));
    auto root=[&](std::size_t x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return x;};
    for(auto [a,b]:cards){auto u=root(id.at(a)),v=root(id.at(b));if(u!=v){if(size[u]<size[v])std::swap(u,v);parent[v]=u;size[u]+=size[v];edges[u]+=edges[v];}++edges[u];}
    std::size_t out=0;for(std::size_t i=0;i<n;++i)if(parent[i]==i)out+=std::min(size[i],edges[i]);return out;
}
} // namespace eez::daily
