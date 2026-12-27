#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTwoRoadExcursions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTwoRoadExcursions.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct DisjointTwoRoadExcursions {
    struct Trip{int start,via,end,first,second;};
    static std::vector<Trip> solve(int n,std::span<const std::pair<int,int>> e) {
        using namespace transport_detail;check(n>=0);int m=size(e.size());
        std::vector<std::vector<int>> g(n),pool(n);std::vector<int> parent(n,-2),tree(n,-1),order;
        std::vector<char> used(m);auto other=[&](int id,int u){auto [a,b]=e[id];return a==u?b:a;};
        for(int i=0;i<m;++i){auto [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(i);g[b].push_back(i);}
        for(int root=0;root<n;++root)if(parent[root]==-2){
            std::size_t begin=order.size();parent[root]=-1;order.push_back(root);
            for(std::size_t j=begin;j<order.size();++j){int u=order[j];for(int id:g[u])if(!used[id]){
                used[id]=1;int v=other(id,u);
                if(parent[v]==-2){parent[v]=u;tree[v]=id;order.push_back(v);}else pool[u].push_back(id);
            }}
        }
        std::vector<Trip> out;
        for(auto it=order.rbegin();it!=order.rend();++it){
            int u=*it;if(tree[u]>=0){if(pool[u].size()%2)pool[u].push_back(tree[u]);else pool[parent[u]].push_back(tree[u]);}
            for(std::size_t i=1;i<pool[u].size();i+=2){
                int a=pool[u][i-1],b=pool[u][i];out.push_back({other(a,u),u,other(b,u),a,b});
            }
        }
        return out;
    }
};
} // namespace eez::daily
