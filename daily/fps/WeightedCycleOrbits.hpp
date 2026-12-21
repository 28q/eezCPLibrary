#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/WeightedCycleOrbits.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/WeightedCycleOrbits.hpp.html
#include "CountingSeries.hpp"

namespace eez::daily::fps998 {

struct WeightedCycleOrbits {
    Series necklaces, bracelets;
    Series primitive_necklaces, primitive_bracelets;
};

// a[w] colors of positive weight w. Count nonempty words by total weight,
// modulo rotations (necklaces), or rotations and reversals (bracelets).
inline WeightedCycleOrbits weighted_cycle_orbits(const Series& a) {
    const usize n=a.size();
    if (!n) return {};
    if (n>ntt998::max_size/2) throw std::length_error("weighted cycle precision");
    counting_detail::check(a);
    auto necklaces=cycle(a);
    Series doubled(n); // one reflected pair must use the same color: A(x^2), not A(x)^2.
    for (usize i=1;i<=(n-1)/2;++i) doubled[2*i]=a[i];
    const mint half=mint(2).inv();
    auto reflection=a+(a.mul(a,n)+doubled)*half;
    // Reuse the length-n buffer for 1 - A(x^2).
    doubled*=mint(-1);
    doubled[0]=1;
    auto fixed=reflection.div(doubled,n);
    auto bracelets=(necklaces+fixed)*half;
    // Unique primitive root of each word, compatible with rotation and reversal.
    // For either orbit relation: all[w] = sum_{k|w} primitive[w/k].
    auto pn=necklaces, pb=bracelets;
    for (usize i=1;i<n;++i) {
        for (usize j=2*i;j<n;j+=i) { pn[j]-=pn[i]; pb[j]-=pb[i]; }
    }
    return {std::move(necklaces),std::move(bracelets),std::move(pn),std::move(pb)};
}

} // namespace eez::daily::fps998
