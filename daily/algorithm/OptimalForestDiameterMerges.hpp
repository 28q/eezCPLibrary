#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalForestDiameterMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalForestDiameterMerges.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
class OptimalForestDiameterMerges{
    UnionFind uf;std::vector<int>diam;
    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<diam.size());}
    static int nonnegative(int n){transport_detail::check(n>=0);return n;}
public:
    OptimalForestDiameterMerges(int n,const std::vector<std::pair<int,int>>&edges):uf(nonnegative(n)),diam(n){
        std::vector<std::vector<int>>g(n);for(auto[a,b]:edges){valid(a);valid(b);transport_detail::check(uf.merge(a,b));g[a].push_back(b);g[b].push_back(a);}
        std::vector<int>dist(n,-1);auto far=[&](int a){std::vector<int>q{a};dist[a]=0;for(std::size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(dist[w]<0){dist[w]=dist[q[i]]+1;q.push_back(w);}
            int last=q.back(),d=dist[last];for(int v:q)dist[v]=-1;return std::pair(last,d);};
        for(int v=0;v<n;++v)if(uf.leader(v)==v)diam[v]=far(far(v).first).second;
    }
    int diameter(int v){valid(v);return diam[uf.leader(v)];}
    int merge_regions(int a,int b){valid(a);valid(b);a=uf.leader(a);b=uf.leader(b);if(a==b)return diam[a];
        int x=diam[a],y=diam[b],z=std::max({x,y,1+x/2+x%2+y/2+y%2});uf.merge(a,b);diam[uf.leader(a)]=z;return z;}
};
} // namespace eez::daily
