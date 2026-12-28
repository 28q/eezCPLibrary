#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalClosestCityGroupMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalClosestCityGroupMerges.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <tuple>
#include <queue>
#include <optional>
#include <functional>
#include <cstdlib>

namespace eez::daily {
class IncrementalClosestCityGroupMerges {
    using I=std::int64_t;using E=std::tuple<I,int,int>;int cap;UnionFind uf;std::vector<std::pair<int,int>> p;
    std::priority_queue<E,std::vector<E>,std::greater<E>> q;
public:
    explicit IncrementalClosestCityGroupMerges(int capacity):cap(capacity),uf(capacity>=0?capacity:0){transport_detail::check(cap>=0);}
    int add(int x,int y){int n=transport_detail::size(p.size());transport_detail::check(n<cap);
        for(int i=0;i<n;++i)q.emplace(std::abs(I(x)-p[i].first)+std::abs(I(y)-p[i].second),i,n);
        p.emplace_back(x,y);return n;}
    bool same(int a,int b){transport_detail::check(a>=0&&b>=0&&std::size_t(a)<p.size()&&std::size_t(b)<p.size());return uf.same(a,b);}
    std::optional<I> join_nearest(){
        while(!q.empty()){auto [d,a,b]=q.top();q.pop();if(!uf.merge(a,b))continue;
            while(!q.empty()&&std::get<0>(q.top())==d){auto [w,u,v]=q.top();(void)w;q.pop();uf.merge(u,v);}return d;}
        return std::nullopt;
    }
};
} // namespace eez::daily
