#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SummitLevelGoodTreePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SummitLevelGoodTreePaths.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>

namespace eez::daily {
inline std::uint64_t summit_level_good_tree_paths(const std::vector<int>& p,const std::vector<std::int32_t>& height){
    using namespace transport_detail;Tree t(p);check(p.size()==height.size());auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);
    std::vector<int> ord(t.n),cnt(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int a,int b){return height[a]<height[b];});
    UnionFind uf(t.n);U answer=t.n;
    for(int l=0;l<t.n;){int r=l;while(r<t.n && height[ord[r]]==height[ord[l]])++r;
        for(int i=l;i<r;++i){int v=ord[i];for(int u:adj[v])if(height[u]<=height[v])uf.merge(u,v);}
        for(int i=l;i<r;++i){int a=uf.leader(ord[i]);answer+=cnt[a]++;}
        for(int i=l;i<r;++i)cnt[uf.leader(ord[i])]=0;
        l=r;
    }
    return answer;
}
} // namespace eez::daily
