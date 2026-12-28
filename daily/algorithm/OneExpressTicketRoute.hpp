#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneExpressTicketRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneExpressTicketRoute.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"

namespace eez::daily {
struct OneExpressTicketRoute {
    struct Edge {int u,v;std::uint32_t time;};
    struct Result {std::uint64_t time;std::vector<int> stations;int ticket,board;};
    static std::optional<Result> shortest(int n,const std::vector<Edge>& common,const std::vector<Edge>& express,int s,int t) {
        using transport_detail::check;using U=std::uint64_t;
        auto legal=[n](int v){return 0<=v && v<n;};check(legal(s)&&legal(t));WeightedDigraph g(n);
        for(auto [u,v,w]:common){check(legal(u)&&legal(v));g[u].push_back({v,w});g[v].push_back({u,w});}
        auto a=dijkstra(g,s),b=dijkstra(g,t);int num=transport_detail::size(express.size());
        U inf=std::numeric_limits<U>::max(),best=a.dist[t]?static_cast<U>(*a.dist[t]):inf;
        int ticket=-1,board=-1,exit=-1;
        for(int j=0;j<num;++j){
            auto [u,v,w]=express[j];check(legal(u)&&legal(v));
            for(int k=0;k<2;++k){
                if(a.dist[u] && b.dist[v]){
                    U cost=static_cast<U>(*a.dist[u])+static_cast<U>(*b.dist[v]);
                    if(w<=inf-cost && cost+w<best){best=cost+w;ticket=j;board=u;exit=v;}
                }
                std::swap(u,v);
            }
        }
        if(best==inf)return std::nullopt;
        if(ticket<0)return Result{best,a.path(t),-1,-1};
        auto path=a.path(board),end=b.path(exit);path.insert(path.end(),end.rbegin(),end.rend());
        return Result{best,std::move(path),ticket,board};
    }
};
} // namespace eez::daily
