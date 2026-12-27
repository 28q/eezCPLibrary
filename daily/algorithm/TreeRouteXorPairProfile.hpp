#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRouteXorPairProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRouteXorPairProfile.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct TreeRouteXorPairProfile {
    using U=std::uint64_t;struct Result{std::array<U,64> one_pairs{};
        std::uint32_t sum_mod(std::uint32_t mod)const{transport_detail::check(mod>0);U a=0;
            for(int i=64;i-->0;)a=(2*a+one_pairs[i]%mod)%mod;
            return static_cast<std::uint32_t>(a);}};
    static Result profile(std::span<const int> p,std::span<const U> weight){
        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());Result a;std::vector<U> val(t.n);
        for(int v:t.order){if(p[v]>=0)val[v]=val[p[v]]^weight[v];for(int i=0;i<64;++i)a.one_pairs[i]+=(val[v]>>i)&1;}
        for(auto& c:a.one_pairs)c*=U(t.n)-c;
        return a;
    }
};
} // namespace eez::daily
