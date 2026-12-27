#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonForestRoadAugmentations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonForestRoadAugmentations.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct CommonForestRoadAugmentations {
    using Edge=std::pair<int,int>;
    static std::vector<Edge> maximum(int n,const std::vector<Edge>& first,const std::vector<Edge>& second) {
        using namespace transport_detail;check(n>=1);UnionFind a(n),b(n);
        auto init=[&](UnionFind& f,const auto& e){for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);check(f.merge(u,v));}};
        init(a,first);init(b,second);std::vector<Edge> added;
        auto link=[&](int u,int v){a.merge(u,v);b.merge(u,v);added.emplace_back(u,v);};
        for(int v=1;v<n;++v)if(!a.same(0,v)&&!b.same(0,v))link(0,v);
        std::vector<int>x,y;for(int v=0;v<n;++v){if(a.leader(v)==v&&!a.same(v,0))x.push_back(v);if(b.leader(v)==v&&!b.same(v,0))y.push_back(v);}
        for(std::size_t i=0;i<std::min(x.size(),y.size());++i)link(x[i],y[i]);
        return added;
    }
};
} // namespace eez::daily
