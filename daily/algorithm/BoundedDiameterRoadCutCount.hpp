#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterRoadCutCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterRoadCutCount.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint32_t bounded_diameter_road_cut_count(const std::vector<int>& p,int diameter,std::uint32_t mod){
    using namespace transport_detail;Tree t(p);check(diameter>=0 && mod);diameter=std::min(diameter,t.n-1);
    std::vector<std::vector<U>> dp(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={1%mod};
        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];int A=size(a.size()),B=size(b.size());
            std::vector<U> next(std::max(A,std::min(diameter+1,B+1)));U sum=0;for(U x:b)sum=(sum+x)%mod;
            for(int i=0;i<A;++i){next[i]=(next[i]+a[i]*sum)%mod;
                for(int j=0;j<B && j<diameter-i;++j){int h=std::max(i,j+1);next[h]=(next[h]+a[i]*b[j])%mod;}}
            a.swap(next);std::vector<U>().swap(b);
        }
    }
    U ans=0;for(U x:dp[t.root])ans=(ans+x)%mod;return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
