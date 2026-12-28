#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct PartitionRoadsIntoTwoHopTrips {
    struct Trip{int start,middle,finish,left,right;};
    static std::optional<std::vector<Trip>> split(int n,const std::vector<std::pair<int,int>>& e) {
        using namespace transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<int>>adj(n),pending(n);auto pairs=e;
        for(int i=0;i<m;++i){auto [u,v]=e[i];check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].push_back(i);adj[v].push_back(i);if(u>v)std::swap(pairs[i].first,pairs[i].second);}
        std::sort(pairs.begin(),pairs.end());check(std::adjacent_find(pairs.begin(),pairs.end())==pairs.end());
        auto other=[&](int id,int v){return e[id].first==v?e[id].second:e[id].first;};
        std::vector<int>pe(n,-2),order;std::vector<bool>tree(m);
        for(int r=0;r<n;++r)if(pe[r]==-2){auto i=order.size();order.push_back(r);pe[r]=-1;for(;i<order.size();++i){int v=order[i];for(int id:adj[v]){int u=other(id,v);if(pe[u]==-2){pe[u]=id;tree[id]=true;order.push_back(u);}}}}
        for(int i=0;i<m;++i)if(!tree[i])pending[e[i].first].push_back(i);
        std::vector<Trip>ans;for(auto it=order.rbegin();it!=order.rend();++it){int v=*it;auto& a=pending[v];
            if(a.size()%2){if(pe[v]<0)return std::nullopt;a.push_back(pe[v]);}else if(pe[v]>=0)pending[other(pe[v],v)].push_back(pe[v]);
            for(std::size_t j=0;j<a.size();j+=2)ans.push_back({other(a[j],v),v,other(a[j+1],v),a[j],a[j+1]});}
        return ans;
    }
};
} // namespace eez::daily
