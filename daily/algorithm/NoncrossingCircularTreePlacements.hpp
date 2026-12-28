#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingCircularTreePlacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingCircularTreePlacements.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct NoncrossingCircularTreePlacements {
    static std::uint32_t count(const std::vector<int>& p,std::uint32_t mod){
        transport_detail::Tree t(p);transport_detail::check(mod>0);std::uint64_t ans=std::uint32_t(t.n)%mod;
        for(int v:t.order){std::size_t d=t.child[v].size()+(p[v]>=0);for(std::size_t j=2;j<=d;++j)ans=ans*j%mod;}
        return static_cast<std::uint32_t>(ans);
    }
};
} // namespace eez::daily
