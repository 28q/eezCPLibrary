#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpectedUnmarkedSeedHubs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedUnmarkedSeedHubs.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct ExpectedUnmarkedSeedHubs {
    static int expectation(std::span<const int> p){
        transport_detail::Tree t(p);constexpr std::int64_t mod=1000000007;std::vector<std::int64_t> powers(std::size_t(t.n)+1,1);
        std::int64_t inv=1;for(int i=0;i<t.n;++i){powers[std::size_t(i)+1]=2*powers[i]%mod;inv=inv*((mod+1)/2)%mod;}
        std::vector<int> sub(t.n,1);for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)sub[p[*it]]+=sub[*it];
        std::int64_t sum=0;for(int i=0;i<t.n;++i){std::int64_t ways=powers[t.n-1]-1-(powers[t.n-sub[i]]-1);
            for(int j:t.child[i])ways-=powers[sub[j]]-1;
            sum=(sum+ways)%mod;}
        return int((sum+mod)%mod*inv%mod);
    }
};
} // namespace eez::daily
