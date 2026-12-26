#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeNetworkDirectionFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WholeNetworkDirectionFlips.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <functional>
#include <optional>
#include <queue>
#include <tuple>
#include <utility>

namespace eez::daily {
inline std::optional<std::uint64_t> whole_network_direction_flips(int n,const std::vector<std::pair<int,int>>& edges,int s,int t,std::uint32_t flip_cost){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);
    std::vector<std::array<std::vector<int>,2>>g(n);for(auto [u,v]:edges){check(u>=0&&u<n&&v>=0&&v<n);g[u][0].push_back(v);g[v][1].push_back(u);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>d(n,{hi,hi});using S=std::tuple<U,int,int>;
    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);
    auto relax=[&](int v,int p,U x){if(x<d[v][p]){d[v][p]=x;q.emplace(x,v,p);}};
    while(!q.empty()){auto [x,v,p]=q.top();q.pop();if(x!=d[v][p])continue;if(v==t)return x;
        relax(v,p^1,x+flip_cost);for(int w:g[v][p])relax(w,p,x+1);}
    return std::nullopt;
}
} // namespace eez::daily
