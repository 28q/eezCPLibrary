#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedEdgeSquareFares.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedEdgeSquareFares.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct SquaredPairRoad{int a,b;std::uint8_t weight;};
inline std::vector<std::optional<std::uint64_t>> paired_edge_square_fares(int n,const std::vector<SquaredPairRoad>&roads,int s,std::size_t max_states=8000000){
    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,unsigned>>>g(n);unsigned w=0;
    for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);w=std::max(w,unsigned(e.weight));}
    std::size_t width=w+2;if(std::size_t(n)>max_states/width)throw std::length_error("paired fare states");
    constexpr U inf=std::numeric_limits<U>::max();using P=std::pair<U,std::size_t>;std::vector<U>d(std::size_t(n)*width,inf);
    std::priority_queue<P,std::vector<P>,std::greater<P>>q;auto push=[&](int v,unsigned hold,U x){auto key=std::size_t(v)*width+hold;if(x<d[key]){d[key]=x;q.emplace(x,key);}};
    push(s,0,0);while(!q.empty()){auto[x,key]=q.top();q.pop();if(x!=d[key])continue;auto v=key/width;auto hold=unsigned(key%width);
        for(auto[to,c]:g[v]){if(!hold)push(to,c+1,x);else{U sum=hold-1+c;push(to,0,x+sum*sum);}}}
    std::vector<std::optional<U>>a(n);for(int v=0;v<n;++v)if(d[std::size_t(v)*width]!=inf)a[v]=d[std::size_t(v)*width];return a;
}
} // namespace eez::daily
