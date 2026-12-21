#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicBipartite.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicBipartite.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ActiveBipartiteEdge { std::int64_t begin,end; int u,v; };
struct TemporalParityQuery { std::int64_t time; int u=-1,v=-1; };
enum class ParityStatus { not_queried, disconnected, inconsistent, same, opposite };
struct TemporalBipartiteAnswer {
    int components,non_bipartite;
    ParityStatus relation;
    bool bipartite() const { return non_bipartite==0; }
};

inline std::vector<TemporalBipartiteAnswer> offline_dynamic_bipartite(
    int n,std::span<const ActiveBipartiteEdge> edges,std::span<const TemporalParityQuery> queries) {
    using Size=std::size_t;
    if (n<0) throw std::invalid_argument("negative temporal graph size");
    auto check=[&](int a) { if (a<0 || a>=n) throw std::out_of_range("temporal vertex"); };
    for (auto [l,r,u,v]:edges) {
        check(u);check(v);
        if (l>r) throw std::invalid_argument("reversed temporal interval");
    }
    for (auto [time,u,v]:queries) { (void)time; if (u!=-1 || v!=-1) { check(u); check(v); } }
    const Size q=queries.size();
    if (!q) return {};
    std::vector<Size> order(q);
    std::iota(order.begin(),order.end(),Size{0});
    std::sort(order.begin(),order.end(),[&](Size a,Size b){return queries[a].time<queries[b].time;});
    Size base=1;
    while (base<q) {
        if (base>std::numeric_limits<Size>::max()/2) throw std::length_error("too many temporal queries");
        base*=2;
    }
    if (base>std::vector<std::vector<std::pair<int,int>>>{}.max_size()/2)
        throw std::length_error("too many temporal queries");
    std::vector<std::vector<std::pair<int,int>>> bucket(2*base);
    auto rank=[&](std::int64_t t) {
        return base+static_cast<Size>(std::lower_bound(order.begin(),order.end(),t,[&](Size i,std::int64_t x){
            return queries[i].time<x;
        })-order.begin());
    };
    for (auto [a,b,u,v]:edges) {
        for (Size l=rank(a),r=rank(b);l<r;l/=2,r/=2) {
            if (l&1) bucket[l++].emplace_back(u,v);
            if (r&1) bucket[--r].emplace_back(u,v);
        }
    }

    std::vector<int> parent(n),size(n,1),parity(n);
    std::iota(parent.begin(),parent.end(),0);
    std::vector<bool> bad(n);
    int components=n,broken=0;
    struct Change { int root,child,old_size,prev_components,prev_broken; bool old_bad; };
    std::vector<Change> history;
    auto find=[&](int v) {
        int p=0;
        while (v!=parent[v]) { p^=parity[v]; v=parent[v]; }
        return std::pair{v,p};
    };
    auto apply=[&](int u,int v) {
        auto [a,x]=find(u);
        auto [b,y]=find(v);
        if (a==b) {
            if (x==y && !bad[a]) {
                history.push_back({a,-1,size[a],components,broken,false});
                bad[a]=true; ++broken;
            }
            return;
        }
        if (size[a]<size[b]) std::swap(a,b);
        history.push_back({a,b,size[a],components,broken,bad[a]});
        broken-=int(bad[a])+int(bad[b]);
        parent[b]=a; parity[b]=x^y^1; size[a]+=size[b]; bad[a]=bad[a] || bad[b];
        broken+=int(bad[a]); --components;
    };
    std::vector<TemporalBipartiteAnswer> ans(q);
    auto dfs=[&](auto&& self,Size k)->void {
        const Size saved=history.size();
        for (auto [u,v]:bucket[k]) apply(u,v);
        if (k<base) { self(self,2*k); self(self,2*k+1); }
        else if (k-base<q) {
            const Size id=order[k-base];
            const auto [time,u,v]=queries[id]; (void)time;
            auto relation=ParityStatus::not_queried;
            if (u!=-1) {
                const auto [a,x]=find(u); const auto [b,y]=find(v);
                if (a!=b) relation=ParityStatus::disconnected;
                else if (bad[a]) relation=ParityStatus::inconsistent;
                else relation=x==y ? ParityStatus::same : ParityStatus::opposite;
            }
            ans[id]={components,broken,relation};
        }
        while (history.size()>saved) {
            const auto h=history.back(); history.pop_back();
            bad[h.root]=h.old_bad; size[h.root]=h.old_size;
            components=h.prev_components; broken=h.prev_broken;
            if (h.child!=-1) { parent[h.child]=h.child; parity[h.child]=0; }
        }
    };
    dfs(dfs,1);
    return ans;
}
}  // namespace eez::daily
