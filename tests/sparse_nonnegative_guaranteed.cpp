#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <vector>

namespace {
using namespace eez::fast;
using U = std::uint64_t;
using W = __uint128_t;
using T = SparseNonnegativeTerm;
using V = std::vector<T>;
using Status = SparseNonnegativeStatus;
constexpr U umax = std::numeric_limits<U>::max();
std::size_t calls = 0, coefficients = 0, overflows = 0, interpolation_levels = 0, bucket_levels = 0;

// No transform, candidate supports, field arithmetic or library helpers.
V oracle(const V& a, const V& b) {
    std::map<U, W> x, y, z;
    W ma = 0, mb = 0;
    for (auto t : a) if (t.coefficient) { x[t.exponent] += t.coefficient; ma += t.coefficient; }
    for (auto t : b) if (t.coefficient) { y[t.exponent] += t.coefficient; mb += t.coefficient; }
    if (x.empty() || y.empty()) return {};
    if (ma > umax || mb > umax || ma * mb > umax || W(x.rbegin()->first) + y.rbegin()->first > umax)
        throw std::overflow_error("oracle");
    for (auto [i, u] : x) for (auto [j, v] : y) z[i + j] += u * v;
    V result;
    for (auto [k, v] : z) result.push_back({k, static_cast<U>(v)});
    return result;
}

void check(const V& a, const V& b, bool forced = true, std::size_t limit = SIZE_MAX) {
    bool expect_overflow = false;
    V want;
    try { want = oracle(a, b); } catch (const std::overflow_error&) { expect_overflow = true; }
    SparseNonnegativeOptions o;
    o.method = SparseNonnegativeMethod::deterministic;
    o.max_output = limit;
    try {
        const auto got = forced ? sparse_nonnegative_convolution(a, b, o) : sparse_nonnegative_convolution(a, b);
        assert(!expect_overflow);
        interpolation_levels += got.support_interpolations;
        bucket_levels += got.support_bucket_levels;
        if (want.size() > limit) assert(got.status == Status::output_limit && got.terms.empty());
        else { assert(got.status == Status::exact && got.terms == want); coefficients += want.size(); }
    } catch (const std::overflow_error&) { assert(expect_overflow); ++overflows; }
    ++calls;
}

V shape(std::mt19937_64& rng, unsigned n, U offset, U span, U stride, unsigned kind) {
    V v;
    for (unsigned i = 0; i < n; ++i) {
        U q = 0;
        switch (kind % 7) {
            case 0: q = rng() % span; break;
            case 1: q = (U(1) << (1 + rng()%61)) % span; break;
            case 2: q = (U(i)*i*123456789 + i*511) % span; break;
            case 3: q = ((rng()%8)*(span/9) + rng()%17) % span; break;
            case 4: q = (i%2 ? i : i+span/2) % span; break;
            case 5: q = (U(i/2)*998244352 + (i&1)) % span; break;
            default: q = ((U(1) << (rng()%60)) ^ (rng()%8)) % span;
        }
        v.push_back({offset+stride*q, 1+rng()%155});
        if ((rng()&7)==0) v.push_back(v.back());
        if ((rng()&7)==0) v.push_back({rng(),0});
    }
    std::shuffle(v.begin(), v.end(), rng);
    return v;
}
// The library multiplies high/low limbs with a special reduction. This
// independent product uses only addition and conditional subtraction.
W product_reference(W a,W b,W modulus) {
    W z=0;
    while (b) {
        if (b&1) { z+=a; if (z>=modulus) z-=modulus; }
        a+=a; if (a>=modulus) a-=modulus;
        b>>=1;
    }
    return z;
}
void field_and_wide_interpolation(std::mt19937_64& rng) {
    namespace f=eez::fast::sparse_proth_detail;
    namespace d=eez::fast::sparse_lift_detail;
    using F=f::F;
    const W p=F::P;
    const auto residue=[&]{ return ((W(rng())<<64) | rng())%p; };
    for (unsigned i=0;i<18000;++i) {
        const W a=i%7 ? residue() : p-1-(i%41);
        const W b=i%9 ? residue() : p-1-i%89;
        assert((F::raw(a)*F::raw(b)).v==product_reference(a,b,p));
    }
    // Construct three indistinguishable candidate exponents for the six
    // fixed widths used at k=512. A failed plan must do zero transforms,
    // before the polynomial fallback reconstructs the exact product.
    {
        constexpr U period=702375982822306309ULL; // lcm(587,887,1187,737,1487,1037)
        V a{{0,2},{period,3}}, b{{0,3},{period,7}}, got;
        std::vector<U> candidates; for(U i=0;i<510;++i)candidates.push_back(i);
        candidates.push_back(period); candidates.push_back(2*period);
        const auto convolve=[](const std::vector<U>&,const std::vector<U>&)->std::vector<U>{
            throw std::runtime_error("failed bucket isolation started a transform");
        };
        assert(!d::bucket_level(a,b,candidates,convolve,got));
        assert(d::interpolate(a,b,candidates)==oracle(a,b));
    }
    // A successful multi-width recovery with near-maximum mass and both
    // index endpoints represented. Compare the wrap-u64 kernel's output
    // against the independent wide oracle, including many zero candidates.
    {
        V a{{0,1},{umax/2,0xffffffffULL-1}}, b{{0,1},{umax-umax/2,0x100000001ULL-1}}, got;
        const auto want=oracle(a,b); std::vector<U> candidates;
        for(auto t:want)candidates.push_back(t.exponent);
        for(unsigned i=0;i<763;++i)candidates.push_back(rng());
        std::sort(candidates.begin(),candidates.end());
        candidates.erase(std::unique(candidates.begin(),candidates.end()),candidates.end());
        unsigned transforms=0;
        const auto convolve=[&](const std::vector<U>& x,const std::vector<U>& y){
            ++transforms; return convolution_wrap_u64(x,y);
        };
        assert(d::bucket_level(a,b,candidates,convolve,got));
        assert(transforms>1 && got==want);
    }
    // Test transform threshold, odd product degree, and roots cache growth.
    for (unsigned n : {4u,20u,21u,33u,62u,71u}) {
        f::Poly x(n), y(n+3);
        std::vector<W> want(2*n+2);
        for (auto& a:x) a=F::raw(residue());
        for (auto& b:y) b=F::raw(residue());
        for (unsigned i=0;i<x.size();++i) for (unsigned j=0;j<y.size();++j) {
            auto& t=want[i+j];t+=product_reference(x[i].v,y[j].v,p);if(t>=p)t-=p;
        }
        const auto z=f::mul(x,y);
        assert(z.size()==want.size());
        for (unsigned i=0;i<z.size();++i) assert(z[i].v==want[i]);
    }
    // Forcing the algebraic primitive is important: public deterministic
    // dispatch deliberately enumerates very small support pairs directly.
    for (unsigned z=0;z<8;++z) {
        V a{{0,1},{1,1},{12,3},{umax/2,5},{umax/2-3,7}},
          b{{0,11},{2,15},{19,1},{umax-umax/2,17},{umax-umax/2-7,19}};
        if (z%2) {
            U ma=0,mb=0;for(auto t:a)ma+=t.coefficient;for(auto t:b)mb+=t.coefficient;
            a.back().coefficient+=0xffffffffULL-ma; b.back().coefficient+=0x100000001ULL-mb;
        }
        auto want=oracle(a,b);
        std::vector<U> candidates{0,umax,umax-1,umax-2,U(1)<<63,(U(1)<<63)-1,998244352,998244353};
        for(auto t:want)candidates.push_back(t.exponent);
        for(unsigned j=0;j<20+z*5;++j)candidates.push_back(rng());
        std::sort(candidates.begin(),candidates.end());
        candidates.erase(std::unique(candidates.begin(),candidates.end()),candidates.end());
        auto got=d::interpolate(a,b,candidates);assert(got==want);
    }
}

}

int main() {
    std::mt19937_64 rng(0xf21773aa4d011f3ULL);
    field_and_wide_interpolation(rng);
    for (bool force : {false,true}) {
        check({}, {{1,umax},{1,umax}}, force);
        check({{umax,0}}, {{umax,umax},{umax,1}}, force);
        check({{umax,2},{1,0}}, {{0,1}}, force);
        check({{umax,1}}, {{1,1}}, force);
        check({{0,umax},{0,1}}, {{0,1}}, force);
        check({{0,U(1)<<32}}, {{0,U(1)<<32}}, force);
        for (unsigned bit=2; bit<=64; ++bit) {
            const U hi = bit==64 ? umax : (U(1)<<bit)-1;
            check({{0,1},{1,4},{hi/2-1,7},{hi/2,2}}, {{0,4},{1,5},{hi-hi/2,9},{hi-hi/2-1,11}}, force);
        }
        for (U order : {U(1)<<23,U(998244352),U(1004535808),U(2013265920),U(0xffffffff),U(1)<<62,U(1)<<63})
            check({{0,1},{order,11},{1,33},{order-1,500},{order,7}}, {{0,7},{1,4},{3,2},{3,0}}, force);
        for (unsigned z=0; z<400; ++z) {
            const unsigned n=1+rng()%15, m=z%9==0 ? 1 : 1+rng()%16;
            const U span=std::array<U,7>{1,31,517,U(1)<<27,U(1)<<38,U(1)<<49,U(1)<<59}[rng()%7];
            const U oa=rng()%(U(1)<<59), ob=rng()%(U(1)<<59), sa=1+rng()%3, sb=1+rng()%3;
            auto a=shape(rng,n,oa,span,sa,z%7), b=shape(rng,m,ob,span,sb,z/7%7);
            if (z%10<2) { b=a; if (z%10) for (auto& t:b) if (t.coefficient) t.coefficient=1+rng()%101; }
            check(a,b,force);
        }
    }
    // Exponent and total output mass both reach UINT64_MAX exactly. The
    // normalized gcd is one, so none of the high bits can be dropped.
    for (unsigned z=0; z<12; ++z) {
        const U x=umax/2, y=umax-x;
        V a{{0,1}}, b{{0,1}}; U ma=0xffffffffULL-1, mb=0x100000001ULL-1;
        for (unsigned i=0; i<18; ++i) {
            U c=1+rng()%113, d=1+rng()%127; ma-=c; mb-=d;
            a.push_back({rng()%x,c}); b.push_back({rng()%y,d});
        }
        a.push_back({x,ma}); b.push_back({y,mb});
        check(a,b); check(b,a);
    }
    // A genuine exact output has 24 terms, but one coarsened product has
    // 26. An output cap applies only to the final output, not to an
    // intermediate convolution or the superset of a lifting step.
    const V ac{{0,2},{5,3},{17,5},{21,11},{24,13}}, bc{{0,7},{2,11},{9,1},{26,6},{33,18},{38,1}};
    check(ac,bc,true,24); check(ac,bc,true,23); check(ac,bc,true,0);
    // A much more redundant convolution. Independent pairwise oracle above
    // is small enough in tests; coefficients vary and many candidates vanish.
    for (unsigned salt : {1U, 11U, 71U}) {
        V a, b;
        for (unsigned i=0; i<320; ++i) {
            if ((i+salt)%9!=0) a.push_back({U(i)*1000000009+(i%3==1),1+(i*97ULL+salt)%251});
            if ((i+salt)%7!=0) b.push_back({U(i)*1000000009+(i%3==2),1+(i*53ULL+salt)%199});
        }
        const auto levels_before=interpolation_levels+bucket_levels;
        check(a,b);
        assert(interpolation_levels+bucket_levels>levels_before);
    }
    // At intermediate levels there are 81 coarse outputs and <512
    // candidates, so the bucket optimization is disabled. A small fixed
    // quotient-bit perturbation keeps the common stride equal to one.
    {
        V a,b;
        for(U i=0;i<41;++i) {
            a.push_back({(i<<22)+(i&1),1+i%7});
            b.push_back({(i<<22)+(i%3==1),1+i%11});
        }
        const auto before=interpolation_levels;
        check(a,b);
        assert(interpolation_levels>before);
    }
    // Two-argument mode computes rather than exposing the legacy default
    // output budget. Passing Options{} explicitly still opts into the cap.
    V wide(1'000'001);
    for (std::size_t i=0; i<wide.size(); ++i) wide[i] = {U(i)*5+3,1+i%7};
    const V shift{{11,3}};
    auto limited = sparse_nonnegative_convolution(wide,shift,SparseNonnegativeOptions{});
    assert(limited.status==Status::output_limit && limited.terms.empty());
    const auto no_cap = sparse_nonnegative_convolution(wide,shift);
    assert(no_cap.status == Status::exact && no_cap.terms.size()==wide.size());
    for (std::size_t i=0; i<wide.size(); ++i)
        assert((no_cap.terms[i]==T{wide[i].exponent+11,wide[i].coefficient*3}));
    std::cout << "independent comparisons: " << calls << " calls, " << coefficients
              << " coefficients; " << interpolation_levels << " interpolation levels, " << bucket_levels << " bucket levels; " << overflows << " overflow checks; " << wide.size() << " shifted terms\n";
}
