#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueFareNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueFareNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <functional>
#include <utility>

namespace eez::daily {
inline std::vector<std::uint64_t> residue_fares(std::span<const std::uint32_t>a,std::span<const std::uint32_t>b,std::uint32_t mod,int source){
    using namespace transport_detail;int n=size(a.size());check(a.size()==b.size()&&mod>0&&source>=0&&source<n);
    std::vector<U>x;for(int i=0;i<n;++i){x.push_back((U(mod)-a[i]%mod)%mod);x.push_back(b[i]%mod);}
    std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
    int h=size(x.size());check(n<=std::numeric_limits<int>::max()-h);
    std::vector<std::vector<std::pair<int,U>>> g(n+h);
    auto id=[&](U v){return n+static_cast<int>(std::lower_bound(x.begin(),x.end(),v)-x.begin());};
    for(int i=0;i<n;++i){g[i].push_back({id((U(mod)-a[i]%mod)%mod),0});g[id(b[i]%mod)].push_back({i,0});}
    for(int i=0;i<h;++i){int j=(i+1==h?0:i+1);g[n+i].push_back({n+j,(i+1==h?U(mod):0)+x[j]-x[i]});}
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    std::vector<U>d(n+h,std::numeric_limits<U>::max());d[source]=0;q.emplace(0,source);
    while(!q.empty()){auto [v,u]=q.top();q.pop();if(v!=d[u])continue;
        for(auto [w,c]:g[u])if(v+c<d[w]){d[w]=v+c;q.emplace(d[w],w);}}
    d.resize(n);return d;
}
} // namespace eez::daily
