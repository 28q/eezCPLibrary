#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformForkClosure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformForkClosure.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<long double,int> uniform_fork_closure(int n,std::span<const std::pair<int,int>>arcs,int start){
    using namespace transport_detail;check(start>=0&&start<n);int m=size(arcs.size());std::vector<std::vector<int>>g(n);
    for(int i=0;i<m;++i){auto [u,v]=arcs[i];check(u>=0&&u<v&&v<n);g[u].push_back(i);}
    std::vector<long double> e(n),p(n);for(int u=n-2;u>=0;--u){check(!g[u].empty());long double sum=0;
        for(int id:g[u])sum+=e[arcs[id].second];
        e[u]=1+sum/g[u].size();}
    p[start]=1;std::pair<long double,int>res{e[start],-1};
    for(int u=start;u<n-1;++u){long double share=p[u]/g[u].size();int worst=g[u].front();for(int id:g[u]){
            int v=arcs[id].second;p[v]+=share;if(e[v]>e[arcs[worst].second])worst=id;}
        if(g[u].size()>1){long double delta=(e[arcs[worst].second]-(e[u]-1))/(g[u].size()-1);
            long double val=e[start]-p[u]*delta;if(val<res.first)res={val,worst};}}
    return res;
}
} // namespace eez::daily
