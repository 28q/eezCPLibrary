#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockTreeStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClockTreeStarts.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> clock_tree_starts(std::span<const int>reading,std::span<const std::pair<int,int>>roads){
    using namespace transport_detail;int n=size(reading.size());check(n>0&&roads.size()==std::size_t(n-1));for(int x:reading)check(x>=1&&x<=12);
    std::vector<std::vector<int>>g(n);for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);}
    if(n==1)return reading[0]==12?std::vector<int>{0}:std::vector<int>{};
    std::vector<int>c(n,-1),q{0};c[0]=0;int sum[2]{};
    for(std::size_t i=0;i<q.size();++i){int u=q[i];sum[c[u]]=(sum[c[u]]+reading[u])%12;for(int v:g[u])if(c[v]<0){c[v]=1-c[u];q.push_back(v);}}
    check(q.size()==reading.size());std::vector<int>ans;
    for(int v=0;v<n;++v)if((sum[c[v]]+12-sum[1-c[v]])%12<=1)ans.push_back(v);
    return ans;
}
} // namespace eez::daily
