#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUseInspectionBridges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUseInspectionBridges.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::pair<int,bool>>> one_use_inspection_bridges(int n,
        std::span<const std::pair<int,int>>roads,std::span<const int>marked){
    using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<bool>special(m),used(m);for(int id:marked){
        check(id>=0&&id<m&&!special[id]);special[id]=true;}UnionFind uf(n);
    for(int i=0;i<m;++i){auto [u,v]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);if(!special[i])uf.merge(u,v);}
    using E=std::pair<int,bool>;std::vector<std::vector<E>>g(n);for(int id:marked){auto [u,v]=roads[id];
        g[uf.leader(u)].emplace_back(id,false);g[uf.leader(v)].emplace_back(id,true);}
    std::vector<E> ans;if(marked.empty())return ans;int odd=0,s=uf.leader(roads[marked.front()].first);
    for(int i=0;i<n;++i)if(g[i].size()&1){++odd;s=i;}
    if(odd>2)return {};
    std::vector<int>at{s};std::vector<E>incoming;std::vector<std::size_t>pos(n);
    while(!at.empty()){int u=at.back();auto& j=pos[u];while(j<g[u].size()&&used[g[u][j].first])++j;
        if(j==g[u].size()){at.pop_back();if(!incoming.empty()){ans.push_back(incoming.back());incoming.pop_back();}}
        else{auto [id,rev]=g[u][j++];used[id]=true;auto [a,b]=roads[id];at.push_back(uf.leader(rev?a:b));incoming.emplace_back(id,rev);}}
    if(ans.size()!=marked.size())return {};
    std::reverse(ans.begin(),ans.end());return ans;
}
} // namespace eez::daily
