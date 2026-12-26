#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllPairsPreservingRoadRemovals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AllPairsPreservingRoadRemovals.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct DistancePreservingRoad{int u,v;std::uint32_t length;};
inline std::vector<int> all_pairs_preserving_road_removals(int n,const std::vector<DistancePreservingRoad>& roads){
    using namespace transport_detail;check(n>=0);int m=size(roads.size());const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>> d(n,std::vector<U>(n,inf));
    for(int i=0;i<n;++i)d[i][i]=0;
    for(auto [a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n && w);d[a][b]=d[b][a]=std::min(d[a][b],U(w));}
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
    std::vector<std::vector<char>> necessary(n,std::vector<char>(n));
    for(int a=0;a<n;++a)for(int b=0;b<a;++b)if(d[a][b]!=inf){bool direct=true;
        for(int k=0;k<n && direct;++k)if(k!=a && k!=b && d[a][k]!=inf && d[k][b]!=inf && d[a][b]==d[a][k]+d[k][b])direct=false;
        necessary[a][b]=necessary[b][a]=direct;}
    std::vector<int> remove;for(int e=0;e<m;++e){auto[a,b,w]=roads[e];if(w==d[a][b] && necessary[a][b])necessary[a][b]=necessary[b][a]=0;else remove.push_back(e);}
    return remove;
}
} // namespace eez::daily
