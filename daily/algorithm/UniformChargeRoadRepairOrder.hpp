#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformChargeRoadRepairOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformChargeRoadRepairOrder.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct UniformChargeRoadRepairOrder {
    static std::optional<std::vector<int>> solve(std::span<const std::uint32_t> stock,std::span<const std::pair<int,int>> e,std::uint32_t price){
        using namespace transport_detail;int n=size(stock.size()),m=size(e.size());check(n>0);
        std::vector<std::vector<std::pair<int,int>>> g(n);for(int i=0;i<m;++i){auto [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}
        std::vector<int> p(n,-2),incoming(n),order{0};p[0]=-1;for(std::size_t i=0;i<order.size();++i)for(auto [v,id]:g[order[i]])if(p[v]==-2){
            p[v]=order[i];incoming[v]=id;order.push_back(v);}
        std::vector<U> x(stock.begin(),stock.end());U total=0;for(U a:x)total+=a;
        if(size(order.size())!=n||total<U(n-1)*price)return {};
        std::vector<int> early,late;for(auto j=order.rbegin();j!=order.rend();++j){int u=*j;if(u==0)continue;
            if(x[u]>=price){early.push_back(incoming[u]);x[p[u]]+=x[u]-price;}else late.push_back(incoming[u]);}
        early.insert(early.end(),late.rbegin(),late.rend());return early;
    }
};
} // namespace eez::daily
