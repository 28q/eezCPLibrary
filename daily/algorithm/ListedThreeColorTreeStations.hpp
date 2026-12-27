#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ListedThreeColorTreeStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ListedThreeColorTreeStations.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct ListedThreeColorTreeStations {
    static int count(std::span<const int> p,std::span<const int> masks,int mod=1000000007){
        transport_detail::Tree t(p);transport_detail::check(p.size()==masks.size()&&mod>0);std::vector<std::array<std::int64_t,3>>dp(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;transport_detail::check(0<=masks[v]&&masks[v]<8);
            for(int c=0;c<3;++c){auto& f=dp[v][c];f=((masks[v]>>c)&1)%mod;for(int u:t.child[v])f=f*((dp[u][(c+1)%3]+dp[u][(c+2)%3])%mod)%mod;}}
        const auto& r=dp[t.root];return int((r[0]+r[1]+r[2])%mod);
    }
};
} // namespace eez::daily
