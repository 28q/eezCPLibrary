#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairFrontRequeueSurvival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FairFrontRequeueSurvival.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::uint32_t> fair_front_requeue_survival(int n){
    using namespace transport_detail;check(n>=1);constexpr U mod=998244353,half=(mod+1)/2;
    auto inv=[](U z){U a=1;for(U e=mod-2;e;e/=2,z=z*z%mod)if(e%2)a=a*z%mod;return a;};
    std::vector<std::uint32_t> old{1};U pow=2;
    for(int m=1;m<n;++m){pow=2*pow%mod;if(pow==1)throw std::domain_error("singular queue probability");U sum=0,coef=1;
        for(auto q:old){sum=(sum+coef*q)%mod;coef=2*coef%mod;}
        std::vector<std::uint32_t> cur(old.size()+1);cur[0]=static_cast<std::uint32_t>(sum*inv((pow+mod-1)%mod)%mod);
        for(std::size_t i=1;i<cur.size();++i)cur[i]=static_cast<std::uint32_t>((U(cur[i-1])+old[i-1])*half%mod);
        old.swap(cur);}
    return old;
}
} // namespace eez::daily
