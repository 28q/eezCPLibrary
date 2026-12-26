#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportHopMatrix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html
#include "TransportTree.hpp"
#include <utility>
namespace eez::daily::transport_detail {
inline std::vector<std::vector<int>> hop_matrix(int n,const std::vector<std::pair<int,int>>&arcs,bool directed,std::size_t max_cells){
    check(n>=0);if(n&&std::size_t(n)>max_cells/std::size_t(n))throw std::length_error("hop matrix cells");
    std::vector<std::vector<int>>g(n),d(n,std::vector<int>(n,-1));for(auto[a,b]:arcs){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);if(!directed)g[b].push_back(a);}
    for(int s=0;s<n;++s){auto&r=d[s];std::vector<int>q{s};r[s]=0;for(std::size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(r[w]<0){r[w]=r[q[i]]+1;q.push_back(w);}}
    return d;
}
}
