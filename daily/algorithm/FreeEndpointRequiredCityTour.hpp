#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeEndpointRequiredCityTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeEndpointRequiredCityTour.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <queue>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::int64_t,std::vector<int>>> required_city_tour(int n,std::span<const std::pair<int,int>>roads,std::span<const int>required){
    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);for(auto [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}
    std::vector<int>r;std::vector<bool>seen(n);for(int u:required){check(u>=0&&u<n);if(!seen[u]){seen[u]=true;r.push_back(u);}}
    using A=std::pair<std::int64_t,std::vector<int>>;int k=size(r.size());if(!k)return A{};if(k>20)throw std::length_error("required-city tour supports 20 terminals");
    std::vector<std::vector<int>>ds(k,std::vector<int>(k));for(int i=0;i<k;++i){std::vector<int>d(n,-1);std::queue<int>q;q.push(r[i]);d[r[i]]=0;
        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}
        for(int j=0;j<k;++j){if(d[r[j]]<0)return {};ds[i][j]=d[r[j]];}}
    unsigned all=(1u<<k)-1;constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>dp((std::size_t(all)+1)*k,hi);
    auto at=[&](unsigned m,int i)->std::int64_t&{return dp[std::size_t(m)*k+i];};
    for(int i=0;i<k;++i)at(1u<<i,i)=0;
    for(unsigned m=1;m<=all;++m)for(unsigned p=m;p;p&=p-1){int i=std::countr_zero(p);if(at(m,i)==hi)continue;
        for(unsigned v=all^m;v;v&=v-1){int j=std::countr_zero(v);auto&x=at(m|(1u<<j),j);x=std::min(x,at(m,i)+ds[i][j]);}}
    int last=0;for(int i=1;i<k;++i)if(at(all,i)<at(all,last))last=i;
    A ans{at(all,last),{}};unsigned m=all;while(m){ans.second.push_back(r[last]);auto cost=at(m,last);m^=1u<<last;
        for(unsigned b=m;b;b&=b-1){int j=std::countr_zero(b);if(at(m,j)+ds[j][last]==cost){last=j;break;}}}
    std::reverse(ans.second.begin(),ans.second.end());return ans;
}
} // namespace eez::daily
