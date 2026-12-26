#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTerritoryRace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTerritoryRace.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct AlternatingTreeTerritories{int first_size,second_size;bool first_wins()const{return first_size>second_size;}};
inline AlternatingTreeTerritories alternating_tree_territory_race(const std::vector<int>& p,int first,int second){
    using namespace transport_detail;
    Tree t(p);check(0<=first && first<t.n && 0<=second && second<t.n && first!=second);
    auto dist=[&](int src){
        std::vector<int> q{src},d(t.n,-1);d[src]=0;
        for(std::size_t i=0;i<q.size();++i){int v=q[i];
            auto push=[&](int u){if(u!=-1 && d[u]<0){d[u]=d[v]+1;q.push_back(u);}};
            push(p[v]);for(int u:t.child[v])push(u);
        }
        return d;
    };
    auto d=dist(first),e=dist(second);int a=0;
    for(int v=0;v<t.n;++v)a+=(d[v]<=e[v]);
    return {a,t.n-a};
}
} // namespace eez::daily
