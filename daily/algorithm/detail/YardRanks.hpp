#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/YardRanks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html
#include "TransportTree.hpp"
#include <map>
#include <optional>
namespace eez::daily::transport_detail {
inline std::optional<std::vector<int>> ranks(std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    int n=size(q.size());std::map<int,int> pos;
    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);
    std::vector<int> a(n);std::vector<char> seen(n);
    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return std::nullopt;
        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}
    return a;
}
}
