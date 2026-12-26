#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromeLabeledItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromeLabeledItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct MarkedArc{int from,to;std::uint32_t label;};
inline std::optional<std::uint64_t> palindrome_itinerary_length(int n,std::span<const MarkedArc>arcs,int s,int t,std::size_t state_limit=4000000){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);if(std::size_t(n)>state_limit/std::size_t(n))throw std::length_error("palindrome itinerary state cap");
    using P=std::pair<int,std::uint32_t>;std::vector<std::vector<P>>in(n),out(n);for(auto [u,v,c]:arcs){check(u>=0&&u<n&&v>=0&&v<n);out[u].emplace_back(v,c);in[v].emplace_back(u,c);}
    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(std::size_t(n)*n,inf);std::queue<std::pair<int,int>>q;
    auto insert=[&](int u,int v,U k){auto& f=d[std::size_t(u)*n+v];if(f==inf){f=k;q.emplace(u,v);}};
    for(int v=0;v<n;++v)insert(v,v,0);
    for(auto [u,v,c]:arcs){(void)c;insert(u,v,1);}
    while(!q.empty()){auto [u,v]=q.front();q.pop();U x=d[std::size_t(u)*n+v];if(u==s&&v==t)return x;
        for(auto [a,c]:in[u])for(auto [b,f]:out[v])if(c==f)insert(a,b,x+2);}
    return {};
}
} // namespace eez::daily
