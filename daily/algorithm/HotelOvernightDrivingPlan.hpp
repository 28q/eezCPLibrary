#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HotelOvernightDrivingPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HotelOvernightDrivingPlan.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"

namespace eez::daily {
struct HotelOvernightDrivingPlan {
    struct Road {int u,v;std::uint32_t minutes;};
    static std::optional<std::vector<int>> stops(int n,const std::vector<Road>& roads,int s,int t,
                                                 const std::vector<int>& hotels,std::int64_t limit){
        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};
        check(legal(s)&&legal(t)&&limit>=0);WeightedDigraph g(n);
        for(auto [u,v,c]:roads){check(legal(u)&&legal(v));g[u].push_back({v,c});g[v].push_back({u,c});}
        std::vector<int> v{s};std::vector<bool> used(n);used[s]=used[t]=true;
        for(int h:hotels){check(legal(h));if(!used[h]){used[h]=true;v.push_back(h);}}
        if(s==t)return std::vector<int>{};
        int goal=transport_detail::size(v.size());v.push_back(t);
        std::vector<int> parent(v.size(),-1),q{0};parent[0]=0;
        for(std::size_t i=0;i<q.size();++i){
            int j=q[i];auto d=dijkstra(g,v[j]);for(int k=1;k<=goal;++k){
                if(parent[k]>=0||!d.dist[v[k]]||*d.dist[v[k]]>limit)continue;
                parent[k]=j;
                if(k==goal){
                    std::vector<int> path;
                    for(int p=j;p!=0;p=parent[p])path.push_back(v[p]);
                    std::reverse(path.begin(),path.end());return path;
                }
                q.push_back(k);
            }
        }
        return std::nullopt;
    }
};
} // namespace eez::daily
