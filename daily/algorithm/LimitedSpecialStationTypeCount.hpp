#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedSpecialStationTypeCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedSpecialStationTypeCount.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
inline std::uint32_t limited_special_station_type_count(const std::vector<int>& p,std::uint32_t m,std::uint32_t k,int x,std::uint32_t mod){
    using namespace transport_detail;Tree t(p);check(k>=1 && k<=m && x>=0 && mod>0);using B=std::array<U,3>;x=std::min(x,t.n);std::vector<std::vector<B>> dp(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto& a=dp[v];a.resize(x?2:1);a[0]={U(k-1)%mod,0,U(m-k)%mod};if(x)a[1][1]=1%mod;
        for(int u:t.child[v]){const auto& b=dp[u];auto len=std::min<std::size_t>(static_cast<std::size_t>(x)+1,a.size()+b.size()-1);std::vector<B> out(len);
            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size() && i+j<len;++j)for(int left=0;left<3;++left)for(int right=0;right<3;++right){
                if((left==1 && right!=0)||(right==1 && left!=0))continue;
                auto& z=out[i+j][left];z=(z+a[i][left]*b[j][right])%mod;}
            a.swap(out);std::vector<B>().swap(dp[u]);}}
    U ans=0;for(const auto& row:dp[t.root])for(U z:row)ans=(ans+z)%mod;
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
