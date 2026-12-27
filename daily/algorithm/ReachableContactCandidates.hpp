#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReachableContactCandidates.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReachableContactCandidates.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct ReachableContactCandidates {
    using Edge=std::pair<int,int>;
    static std::vector<int> counts(int n,std::span<const Edge> direct,std::span<const Edge> blocked){
        using transport_detail::check;check(n>=0);UnionFind uf(n);std::vector<Edge> exclude;
        for(bool active:{true,false})for(auto [u,v]:(active?direct:blocked)){check(0<=u&&u<n&&0<=v&&v<n);if(u==v)continue;
            if(active)uf.merge(u,v);
            if(u>v)std::swap(u,v);
            exclude.emplace_back(u,v);}
        std::sort(exclude.begin(),exclude.end());exclude.erase(std::unique(exclude.begin(),exclude.end()),exclude.end());
        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=uf.size(i)-1;
        for(auto[u,v]:exclude)if(uf.same(u,v)){--a[u];--a[v];}
        return a;
    }
};
} // namespace eez::daily
