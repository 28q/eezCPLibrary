#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include "../daily/math/AffineFloorMoments.hpp"

using U = std::uint64_t;
using S = std::int64_t;
using W = __int128_t;
using UW = __uint128_t;
using eez::daily::affine_floor_moments;

void brute(U n,U m,S a,S b,U mod) {
    U sums[4]{};
    const auto norm = [mod](W x) {
        x %= W(mod);
        return U(x < 0 ? x + mod : x);
    };
    for (U i=0;i<n;++i) {
        const W x=W(a)*i+b;
        const W y=x/W(m)-(x%W(m)<0);
        const U r=norm(y), r1=norm(y-1);
        const U terms[] = {
            r, U(UW(i)*r % mod),
            y%2==0 ? U(UW(norm(y/2))*r1%mod) : U(UW(r)*norm((y-1)/2)%mod),
            U(UW(r)*r % mod)
        };
        for (int j=0;j<4;++j) sums[j]=U((UW(sums[j])+terms[j]) % mod);
    }
    const auto r=affine_floor_moments(n,m,a,b,mod);
    assert(r.sum==sums[0] && r.index_weighted==sums[1] &&
           r.binomial==sums[2] && r.squares==sums[3]);
}

int main() {
    constexpr U umax=std::numeric_limits<U>::max();
    constexpr S smin=std::numeric_limits<S>::min(), smax=std::numeric_limits<S>::max();
    for (U n=0;n<14;++n)
      for (U m=1;m<=14;++m)
        for (S a=-8;a<=8;++a)
          for (S b=-8;b<=8;++b)
            for (U mod : {U(1),U(2),U(8),U(13),umax}) brute(n,m,a,b,mod);
    std::mt19937_64 rng(567021);
    std::uniform_int_distribution<S> sd(smin,smax);
    for (int i=0;i<12000;++i) {
        const U m=i%2 ? rng()|1 : 1+rng()%50;
        brute(rng()%60,m,sd(rng),sd(rng),rng()|1);
    }
    for (S a : {smin,smax})
      for (S b : {smin,smax})
        for (U m : {U(1),U(2),umax-1,umax}) brute(60,m,a,b,umax);

    const auto minus_one=affine_floor_moments(umax,1,0,-1,umax-1);
    assert(minus_one.sum==umax-2 && minus_one.index_weighted==(umax-1)/2 &&
           minus_one.binomial==1 && minus_one.squares==1);
    const auto high=affine_floor_moments(umax,umax,1,0,umax);
    assert(high.sum==0 && high.index_weighted==0 && high.squares==0);
    try { (void)affine_floor_moments(0,0,0,0,1); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)affine_floor_moments(1,1,0,0,0); assert(false); }
    catch (const std::invalid_argument&) {}
}
