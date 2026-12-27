#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestRoadPathFrequencies.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestRoadPathFrequencies.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
struct HeaviestRoadPathFrequencies {
    struct Road{int u,v;std::int64_t weight;};
    static std::vector<std::uint64_t> solve(int n,std::span<const Road> e) {
        using namespace transport_detail;check(n>0&&size(e.size())==n-1);UnionFind d(n);
        std::vector<int> ids(n-1);std::iota(ids.begin(),ids.end(),0);
        for(auto r:e)check(0<=r.u&&r.u<n&&0<=r.v&&r.v<n&&d.merge(r.u,r.v));
        d=UnionFind(n);std::sort(ids.begin(),ids.end(),[&](int a,int b){return e[a].weight<e[b].weight;});
        std::vector<U> ans(n-1),sub(n);std::vector<std::vector<std::pair<int,int>>> adj(n);
        std::vector<int> parent(n,-2),edge(n,-1);
        for(int l=0,r;l<n-1;l=r){
            r=l;std::vector<int> touched;
            while(r<n-1&&e[ids[r]].weight==e[ids[l]].weight){
                int id=ids[r++],u=d.leader(e[id].u),v=d.leader(e[id].v);
                if(adj[u].empty())touched.push_back(u);
                if(adj[v].empty())touched.push_back(v);
                adj[u].emplace_back(v,id);adj[v].emplace_back(u,id);
            }
            for(int root:touched) if(parent[root]==-2){
                parent[root]=-1;std::vector<int> q{root};U total=0;
                for(std::size_t i=0;i<q.size();++i){int u=q[i];sub[u]=d.size(u);total+=sub[u];
                    for(auto [v,id]:adj[u])if(v!=parent[u]){parent[v]=u;edge[v]=id;q.push_back(v);}
                }
                for(auto it=q.rbegin();it!=q.rend();++it){int u=*it;if(parent[u]>=0){
                    ans[edge[u]]=2*sub[u]*(total-sub[u]);sub[parent[u]]+=sub[u];
                }}
            }
            for(int v:touched){adj[v].clear();parent[v]=-2;}
            for(int i=l;i<r;++i){auto x=e[ids[i]];d.merge(x.u,x.v);}
        }
        return ans;
    }
};
} // namespace eez::daily
