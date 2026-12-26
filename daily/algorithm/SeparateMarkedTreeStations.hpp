#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparateMarkedTreeStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateMarkedTreeStations.hpp.html
#include "detail/TransportTree.hpp"
#include "../tree/VirtualForest.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
class SeparateMarkedTreeStations{
    HeavyLightDecomposition hld;
public:
    SeparateMarkedTreeStations(int n,const std::vector<std::pair<int,int>>&edge,int root=0):hld(n,edge,root){}
    std::optional<std::vector<int>> close(const std::vector<int>&marked)const{
        auto vf=make_virtual_forest(hld,marked);int n=transport_detail::size(vf.vertices.size());std::vector<bool>must(n),live(n);std::vector<std::vector<int>>child(n);
        for(int i:vf.terminal_index)must[i]=true;
        for(int i=0;i<n;++i)if(vf.parent[i]>=0)child[vf.parent[i]].push_back(i);
        std::vector<int>cut;for(auto it=vf.order.rbegin();it!=vf.order.rend();++it){int v=*it,branches=0;for(int w:child[v])if(live[w]){
                ++branches;if(!must[v])continue;int x=vf.vertices[w];if(must[w]){x=hld.parent(x);if(x==vf.vertices[v])return std::nullopt;}cut.push_back(x);}
            if(must[v])live[v]=true;else if(branches>=2)cut.push_back(vf.vertices[v]);else live[v]=branches==1;}
        return cut;
    }
};
} // namespace eez::daily
