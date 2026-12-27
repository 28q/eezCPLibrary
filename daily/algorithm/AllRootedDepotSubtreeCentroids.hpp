#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllRootedDepotSubtreeCentroids.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AllRootedDepotSubtreeCentroids.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>

namespace eez::daily {
struct AllRootedDepotSubtreeCentroids {
    static std::vector<int> centroids(std::span<const int> p){
        transport_detail::Tree t(p);std::vector<int>s(t.n,1),heavy(t.n,-1);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v>=0){s[v]+=s[u];if(heavy[v]<0||s[heavy[v]]<s[u])heavy[v]=u;}}
        std::vector<std::vector<int>> down{heavy};for(int j=1;j<int(std::bit_width(unsigned(t.n)));++j){std::vector<int>a(t.n,-1);const auto&b=down.back();for(int v=0;v<t.n;++v)if(b[v]>=0)a[v]=b[b[v]];down.push_back(std::move(a));}
        std::vector<int>a(t.n);for(int u=0;u<t.n;++u){int x=u;for(auto it=down.rbegin();it!=down.rend();++it){int y=(*it)[x];if(y>=0&&s[y]>s[u]/2)x=y;}a[u]=x;}
        return a;
    }
};
} // namespace eez::daily
