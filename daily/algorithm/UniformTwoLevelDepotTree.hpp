#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformTwoLevelDepotTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformTwoLevelDepotTree.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <functional>

namespace eez::daily {
struct UniformTwoLevelDepotTree {
    struct Plan{int size,center,arms,leaves_per_arm;};
    static std::optional<Plan> maximum(std::span<const int> p){
        transport_detail::Tree t(p);Plan best{0,-1,0,0};std::vector<int>d(t.n);
        for(int v=0;v<t.n;++v)d[v]=int(t.child[v].size())+(p[v]>=0);
        for(int u=0;u<t.n;++u){std::vector<int>a;for(int j:t.child[u])a.push_back(d[j]-1);if(p[u]>=0)a.push_back(d[p[u]]-1);
            std::sort(a.begin(),a.end(),std::greater<int>{});for(std::size_t i=0;i<a.size()&&a[i]>0;++i){int x=int(i+1),y=a[i],n=1+x*(1+y);if(n>best.size)best={n,u,x,y};}}
        if(!best.size)return {};
        return best;
    }
};
} // namespace eez::daily
