#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueMstUnitFareRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueMstUnitFareRaises.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>

namespace eez::daily {
struct UniqueMstUnitFareRaises {
    struct Edge{int u,v;std::int64_t weight;};
    struct Plan{std::vector<int>raise,tree;};
    static Plan plan(int n,const std::vector<Edge>&e){
        transport_detail::check(n>0);int m=transport_detail::size(e.size());
        for(auto x:e)transport_detail::check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n);
        std::vector<int>ord(m);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int a,int b){return e[a].weight<e[b].weight;});
        UnionFind uf(n);Plan z;
        for(int i=0;i<m;){int j=i;std::vector<int>candidate;
            while(j<m&&e[ord[i]].weight==e[ord[j]].weight){int k=ord[j++];if(!uf.same(e[k].u,e[k].v))candidate.push_back(k);}
            for(int k:candidate){if(uf.merge(e[k].u,e[k].v))z.tree.push_back(k);else z.raise.push_back(k);}
            i=j;
        }
        transport_detail::check(uf.component_count()==1);return z;
    }
};
} // namespace eez::daily
