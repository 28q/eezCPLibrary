#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSuccessorStationColors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSuccessorStationColors.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct UniformSuccessorStationColors {
    using Arc=std::pair<int,int>;
    static std::vector<int> classify(int n,std::span<const Arc> edges){
        using transport_detail::check;check(n>=0);UnionFind uf(n);std::vector<int>dest(n,-1);std::vector<Arc> pairs;
        for(auto[u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);if(dest[u]>=0)pairs.emplace_back(dest[u],v);else dest[u]=v;}
        for(std::size_t i=0;i<pairs.size();++i){auto [u,v]=pairs[i];int a=uf.leader(u),b=uf.leader(v);if(a==b)continue;
            int x=dest[a],y=dest[b];if(x>=0&&y>=0)pairs.emplace_back(x,y);uf.merge(a,b);dest[uf.leader(a)]=x<0?y:x;}
        std::vector<int>color(n,-1),out(n);int next=0;for(int i=0;i<n;++i){auto& c=color[uf.leader(i)];if(c<0)c=next++;out[i]=c;}
        return out;
    }
};
} // namespace eez::daily
