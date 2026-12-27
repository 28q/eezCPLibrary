#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousDirectedTripDemands.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousDirectedTripDemands.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/Lowlink.hpp"
#include "../tree/OfflineLCA.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct SimultaneousDirectedTripDemands {
    using Edge=std::pair<int,int>;
    static std::optional<std::vector<Edge>> solve(int n,std::span<const Edge> e,std::span<const Edge> trips){
        using namespace transport_detail;Lowlink c(n,e);int k=size(c.groups.size());
        std::vector<std::vector<std::pair<int,std::size_t>>> g(k);
        for(auto [u,v,id]:c.bridge_forest){g[u].emplace_back(v,id);g[v].emplace_back(u,id);}
        std::vector<int> p(k,-2),order;std::vector<std::size_t> incoming(k);
        for(int s=0;s<k;++s)if(p[s]==-2){std::size_t l=order.size();p[s]=-1;order.push_back(s);
            for(;l<order.size();++l){int u=order[l];for(auto [v,id]:g[u])if(v!=p[u]){p[v]=u;incoming[v]=id;order.push_back(v);}}}
        std::vector<Edge> req;size(trips.size());
        for(auto [u,v]:trips){check(0<=u&&u<n&&0<=v&&v<n);req.emplace_back(c.component[u],c.component[v]);}
        auto lca=offline_lca(p,req);std::vector<long long> up(k),dn(k);
        for(std::size_t i=0;i<req.size();++i){auto [u,v]=req[i];int h=lca[i];if(h<0)return {};
            ++up[u];--up[h];++dn[v];--dn[h];}
        std::vector<Edge> out(e.begin(),e.end());
        // Lowlink's DFS entry order alone cannot identify a parallel parent edge;
        // perform a fresh DFS within each bridgeless part, consuming each edge ID once.
        std::vector<std::vector<std::size_t>> adj(n);
        for(std::size_t i=0;i<e.size();++i)if(!c.is_bridge[i]){auto [u,v]=e[i];adj[u].push_back(i);adj[v].push_back(i);}
        std::vector<char> seen(n),used(e.size());std::vector<std::size_t> pos(n);
        for(int s=0;s<n;++s)if(!seen[s]){std::vector<int> st{s};seen[s]=1;
            while(!st.empty()){int u=st.back();if(pos[u]==adj[u].size()){st.pop_back();continue;}
                auto id=adj[u][pos[u]++];if(used[id])continue;used[id]=1;auto [a,b]=e[id];int v=(a==u?b:a);
                out[id]={u,v};if(!seen[v]){seen[v]=1;st.push_back(v);}}}
        for(auto i=order.rbegin();i!=order.rend();++i){int v=*i;if(p[v]<0)continue;
            if(up[v]&&dn[v])return {};
            auto &road=out[incoming[v]];
            if((c.component[road.first]==v)!=(up[v]>0))std::swap(road.first,road.second);
            up[p[v]]+=up[v];dn[p[v]]+=dn[v];
        }
        return out;
    }
};
} // namespace eez::daily
