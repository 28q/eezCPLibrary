#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreedCompatibleLineRelay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BreedCompatibleLineRelay.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::uint64_t> breed_compatible_line_relay(const std::vector<int>& breed,
    const std::vector<std::vector<int>>& allowed,std::size_t max_states=5000000){
    using namespace transport_detail;int n=size(breed.size()),k=size(allowed.size());check(n>0&&k>0);
    for(auto& row:allowed){check(size(row.size())==k);bits(row);}for(int b:breed)check(b>=0&&b<k);
    if(n==1)return 0;
    if(static_cast<std::size_t>(n)>max_states/static_cast<std::size_t>(k))throw std::length_error("relay states");
    auto idx=[n](int b,int p){return static_cast<std::size_t>(b)*n+p;};
    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(static_cast<std::size_t>(n)*k,inf);
    std::deque<std::pair<std::size_t,U>> q;auto relax=[&](int b,int p,U x,bool free){
        auto s=idx(b,p);if(x>=d[s])return;d[s]=x;if(free)q.emplace_front(s,x);else q.emplace_back(s,x);};
    relax(breed[0],0,0,true);
    while(!q.empty()){auto [s,x]=q.front();q.pop_front();if(x!=d[s])continue;
        int b=static_cast<int>(s/n),p=static_cast<int>(s%n);
        if(p==n-1&&allowed[b][breed[p]])return x;
        if(p)relax(b,p-1,x+1,false);
        if(p+1<n)relax(b,p+1,x+1,false);
        if(allowed[b][breed[p]])relax(breed[p],p,x,true);}
    return std::nullopt;
}
} // namespace eez::daily
