#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenBoundaryStationMarkings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenBoundaryStationMarkings.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::uint32_t even_boundary_station_markings(int n,const std::vector<std::pair<int,int>>& roads,int k){
    using namespace transport_detail;constexpr U mod=998244353;check(n>=0 && U(n)<mod && k>=0 && k<=n);std::vector<int> parity(n);
    for(auto [a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);parity[a]^=1;parity[b]^=1;}
    int odd=0;for(int x:parity)odd+=x;
    std::vector<U> f(n+1,1),inv(n+1,1);for(int i=1;i<=n;++i)f[i]=f[i-1]*i%mod;
    U x=f[n];for(U e=mod-2;e;e/=2){if(e%2)inv[n]=inv[n]*x%mod;x=x*x%mod;}
    for(int i=n;i>0;--i)inv[i-1]=inv[i]*i%mod;
    auto choose=[&](int a,int b)->U{if(b<0 || b>a)return 0;return f[a]*inv[b]%mod*inv[a-b]%mod;};U ans=0;
    for(int i=0;i<=std::min(k,odd);i+=2)ans=(ans+choose(odd,i)*choose(n-odd,k-i))%mod;
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
