#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/NecklaceBraceletCount.hpp
// https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class C>
struct NecklaceBraceletCounts {
    C rotation_orbits, dihedral_orbits;
};

// Divide must divide the exact Burnside numerator by the supplied group order.
// For modular counts, use an invertible group order or retain a multiple of it in the modulus.
template<class C,class Divide>
NecklaceBraceletCounts<C> necklace_bracelet_count(std::uint64_t n,C colors,Divide divide) {
    using U=std::uint64_t;
    if(!n) return {C{1},C{1}};
    if(n>std::numeric_limits<U>::max()/2) throw std::length_error("dihedral order overflows");
    const auto power=[&colors](U e){
        C a=colors,r{1};
        while(e) {
            if(e&1) r=r*a;
            e>>=1;
            if(e) a=a*a;
        }
        return r;
    };
    std::vector<std::pair<U,U>> div{{1,1}}; // divisor and its totient
    const auto add_prime=[&div](U p,U& rem) {
        const auto base=div.size();
        U q=1,phi=1;
        do {
            rem/=p;
            phi*=q==1?p-1:p;
            q*=p;
            for(std::size_t i=0;i<base;++i)
                div.push_back({div[i].first*q,div[i].second*phi});
        } while(rem%p==0);
    };
    auto rem=n;
    if(rem%2==0) add_prime(2,rem);
    for(U p=3;p<=rem/p;p+=2) if(rem%p==0) add_prime(p,rem);
    if(rem>1) add_prime(rem,rem);
    C rot{0};
    for(const auto& [d,phi]:div) rot=rot+static_cast<C>(phi)*power(n/d);
    C refl = n%2 ? static_cast<C>(n)*power(n/2+1)
                  : static_cast<C>(n/2)*(power(n/2)+power(n/2+1));
    return {divide(rot,n),divide(rot+refl,2*n)};
}
}  // namespace eez::daily
