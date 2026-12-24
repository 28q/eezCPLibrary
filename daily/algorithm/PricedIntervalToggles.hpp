#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedIntervalToggles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedIntervalToggles.hpp.html
#include "../graph/SmallTerminalTJoin.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PricedToggleWindow{int left,right,price;};
struct PricedToggleSet{std::int64_t cost;std::vector<std::size_t> ids;};
// Choose priced binary interval toggles. The 22-odd-boundary limit applies
// SEPARATELY to each connected component of available interval endpoints.
inline std::optional<PricedToggleSet> priced_interval_toggles(
        std::span<const int> p,std::span<const int> q,std::span<const PricedToggleWindow> windows){
    if(p.size()!=q.size())return std::nullopt;
    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    const int n=int(p.size());
    std::vector<int> uf(n+1,-1);
    auto root=[&](int v){int u=v;while(uf[u]>=0)u=uf[u];while(v!=u){const int w=uf[v];uf[v]=u;v=w;}return u;};
    for(auto [l,r,c]:windows){
        if(l<0 || l>r || r>n || c<0)return std::nullopt;
        auto a=root(l),b=root(r);if(a==b)continue;if(uf[a]>uf[b])std::swap(a,b);
        uf[a]+=uf[b];uf[b]=a;
    }
    std::vector<int> local(n+1),sizes(n+1);
    std::vector<std::vector<int>> terminals(n+1);
    int previous=0;
    for(int i=0;i<=n;++i){
        int d=0;if(i<n){if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;d=p[i]^q[i];}
        auto a=root(i);local[i]=sizes[a]++;
        if(d!=previous){terminals[a].push_back(local[i]);}previous=d;
    }
    std::vector<std::vector<TJoinEdge>> edges(n+1);std::vector<std::vector<std::size_t>> ids(n+1);
    for(std::size_t j=0;j<windows.size();++j){
        const auto [l,r,c]=windows[j];const auto a=root(l);if(terminals[a].empty() || l==r)continue;
        edges[a].push_back({local[l],local[r],c});ids[a].push_back(j);
    }
    for(const auto& ts:terminals)if(ts.size()%2)return std::nullopt;
    PricedToggleSet out{0,{}};
    for(int i=0;i<=n;++i)if(!terminals[i].empty()){
        auto s=minimum_small_terminal_t_join(sizes[i],edges[i],terminals[i]);if(!s)return std::nullopt;
        if(out.cost>std::numeric_limits<std::int64_t>::max()-s->weight)throw std::overflow_error("toggle price overflow");
        out.cost+=s->weight;for(auto id:s->edges)out.ids.push_back(ids[i][id]);
    }
    return out;
}
}  // namespace eez::daily
