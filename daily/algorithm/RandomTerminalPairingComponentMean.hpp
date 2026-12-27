#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomTerminalPairingComponentMean.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomTerminalPairingComponentMean.hpp.html
#include "detail/TransportTree.hpp"
#include "../math/ModInt.hpp"
#include <bit>

namespace eez::daily {
struct RandomTerminalPairingComponentMean {
    static std::uint32_t solve(int n,std::span<const int> red,std::span<const int> blue){
        using namespace transport_detail;using V=ModInt<998244353>;check(0<=n&&n<=17&&red.size()==blue.size()&&red.size()<998244353);int m=size(red.size());
        std::vector<int> a(n),b(n);for(int x:red){check(0<=x&&x<n);++a[x];}for(int x:blue){check(0<=x&&x<n);++b[x];}
        std::vector<V> fact(m+1,1);for(int i=1;i<=m;++i)fact[i]=fact[i-1]*V(i);
        int lim=1<<n;std::vector<int> r(lim),s(lim);std::vector<V> all(lim),connected(lim);all[0]=1;
        for(int mask=1;mask<lim;++mask){int v=std::countr_zero(unsigned(mask)),p=mask&(mask-1);
            r[mask]=r[p]+a[v];s[mask]=s[p]+b[v];if(r[mask]!=s[mask])continue;
            all[mask]=fact[r[mask]];V count=all[mask];
            // Enumerate complements of the component containing the least vertex.
            for(int u=p;u;u=(u-1)&p)count-=connected[mask^u]*all[u];
            connected[mask]=count;}
        V total=0;for(int i=1;i<lim;++i)total+=connected[i]*all[(lim-1)^i];return (total/fact[m]).value();
    }
};
} // namespace eez::daily
