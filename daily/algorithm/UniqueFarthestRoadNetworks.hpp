#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFarthestRoadNetworks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFarthestRoadNetworks.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct UniqueFarthestRoadNetworks {
    static int count(int n,int mod){
        using I=std::int64_t;transport_detail::check(n>=2&&mod>0);const std::size_t len=std::size_t(n)+1;
        std::vector<std::vector<int>> choose(len,std::vector<int>(len)),joins=choose,dp=choose;
        std::vector<int> p2(len),inside(len);choose[0][0]=inside[0]=p2[0]=1%mod;
        for(int i=1;i<n;++i){p2[i]=int(2LL*p2[i-1]%mod);inside[i]=int(I(inside[i-1])*p2[i-1]%mod);
            choose[i][0]=choose[i][i]=1%mod;for(int j=1;j<i;++j)choose[i][j]=int((I(choose[i-1][j])+choose[i-1][j-1])%mod);
            int b=p2[i]?p2[i]-1:mod-1;joins[i][0]=1%mod;for(int j=1;j<n;++j)joins[i][j]=int(I(joins[i][j-1])*b%mod);}
        dp[1][1]=1%mod;for(int used=1;used<n-1;++used)for(int prev=1;prev<=used;++prev)if(dp[used][prev]){
            int remain=n-1-used;for(int j=1;j<=remain;++j){I ways=I(dp[used][prev])*choose[remain][j]%mod;
                ways=ways*inside[j]%mod*joins[prev][j]%mod;dp[used+j][j]=int((dp[used+j][j]+ways)%mod);}}
        I ans=0;for(int p=1;p<n;++p)ans=(ans+I(dp[n-1][p])*joins[p][1])%mod;return int(ans);
    }
};
} // namespace eez::daily
