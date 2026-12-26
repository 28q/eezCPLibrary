#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumCableEndRewires.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumCableEndRewires.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct CableEndRewire{int edge,old_end,new_end;};
inline std::optional<std::vector<CableEndRewire>> minimum_cable_end_rewires(int n,const std::vector<std::pair<int,int>>& cables){
    using namespace transport_detail;check(n>=0);int m=size(cables.size());UnionFind uf(n);std::vector<int>extra;
    for(int i=0;i<m;++i){auto[u,v]=cables[i];check(u>=0&&u<n&&v>=0&&v<n);if(!uf.merge(u,v))extra.push_back(i);}
    std::vector<CableEndRewire>out;if(n<=1)return out;
    if(m<n-1)return std::nullopt;
    std::vector<std::vector<int>>pool(n);for(int id:extra)pool[uf.leader(cables[id].first)].push_back(id);
    std::vector<int>rich,bare;for(int v=0;v<n;++v)if(uf.leader(v)==v)(pool[v].empty()?bare:rich).push_back(v);
    if(rich.empty())return out;
    std::vector<int>stock=std::move(pool[rich[0]]);
    auto connect=[&](int dest){int id=stock.back();stock.pop_back();out.push_back({id,cables[id].second,dest});};
    for(std::size_t i=1;i<rich.size();++i){int v=rich[i];connect(v);stock.insert(stock.end(),pool[v].begin(),pool[v].end());}
    for(int v:bare)connect(v);
    return out;
}
} // namespace eez::daily
