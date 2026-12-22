#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;
using T=SparseNonnegativeTerm;
using M=SparseNonnegativeMethod;
using S=SparseNonnegativeStatus;

std::vector<T> naive(const std::vector<T>& a,const std::vector<T>& b) {
    std::map<U,__uint128_t> acc;
    for(const auto x:a)for(const auto y:b)if(x.coefficient&&y.coefficient)
        acc[x.exponent+y.exponent]+=__uint128_t(x.coefficient)*y.coefficient;
    std::vector<T> out;
    for(const auto& [x,c]:acc) {
        assert(c<=std::numeric_limits<U>::max());
        out.push_back({x,static_cast<U>(c)});
    }
    return out;
}

static void triangular_direct_cases() {
    SparseNonnegativeOptions opts;
    opts.method=M::direct;
    const U max=std::numeric_limits<U>::max(),g=(U(1)<<32)-1;
    const std::vector<T> a{{max-101,g-1},{max-97,1}},b{{0,g-2},{4,2}};
    opts.max_pair_products=2;
    const auto too_few=sparse_nonnegative_convolution(a,b,opts);
    assert(too_few.status==S::work_limit&&too_few.terms.empty());
    opts.max_pair_products=3;
    const auto tight=sparse_nonnegative_convolution(a,b,opts);
    assert(tight.status==S::exact&&tight.method==M::direct&&tight.terms==naive(a,b));
    const auto square=sparse_nonnegative_convolution(b,b,opts);
    assert(square.status==S::exact&&square.terms==naive(b,b));
    const std::vector<T> shifted{{3,g-2},{8,2}};
    const auto not_aligned=sparse_nonnegative_convolution(a,shifted,opts);
    assert(not_aligned.status==S::work_limit&&not_aligned.terms.empty());

    // Keep an established fast dense route even when a direct triangle
    // fits the work budget. The original ordered product does not fit.
    std::vector<T> dense;
    for(U i=0;i<1001;++i)dense.push_back({i,1});
    const auto d=sparse_nonnegative_convolution(dense,dense);
    assert(d.status==S::exact&&d.method==M::dense&&d.terms.size()==2001);
    for(U k=0;k<d.terms.size();++k)
        assert((d.terms[k]==T{k,1+std::min(k,2000-k)}));
}
int main() {
    triangular_direct_cases();
    SparseNonnegativeOptions o;
    o.max_folds=32;
    o.max_transform=1024;
    std::mt19937_64 rng(20261223);
    unsigned tested=0;
    auto check=[&](const std::vector<T>& a,const std::vector<T>& b,M m) {
        o.method=m;
        const auto exp=naive(a,b);
        const auto got=sparse_nonnegative_convolution(a,b,o);
        if(got.status!=S::exact || got.terms!=exp) {
            std::cerr<<"failure "<<tested<<" mode="<<static_cast<int>(m)<<" status="<<static_cast<int>(got.status)
                     <<" folds="<<got.folds<<" ntt="<<got.largest_transform<<" expected "<<exp.size()<<" got "<<got.terms.size()<<"\n";
            for(const auto* v:{&a,&b,&exp,&got.terms}){for(const auto x:*v)std::cerr<<x.exponent<<":"<<x.coefficient<<" ";std::cerr<<"\n";}
            std::abort();
        }
        ++tested;
    };
    for(int k=0;k<1100;++k) {
        std::vector<T> a(rng()%16),b(rng()%16);
        const U x0=rng()%200, y0=rng()%200;
        for(auto& x:a)x={x0+rng()%32,rng()%1'000'000};
        for(auto& x:b)x={y0+rng()%32,rng()%1'000'000};
        if(k%7==0){for(auto& x:a)x.coefficient%=4;for(auto& x:b)x.coefficient%=4;}
        for(auto m:{M::automatic,M::direct,M::dense,M::folded})check(a,b,m);
    }
    for(int k=0;k<450;++k) {
        std::vector<T> a(1+rng()%10),b(1+rng()%10);
        for(auto& x:a)x={rng()%((1ULL<<62)-1),rng()%101};
        for(auto& x:b)x={rng()%((1ULL<<62)-1),rng()%101};
        check(a,b,M::direct); check(a,b,M::folded);
    }
    const U umax=std::numeric_limits<U>::max();
    for(auto m:{M::automatic,M::direct,M::folded}) {
        check({{0,1ULL<<61},{umax/3,1ULL<<61}},{{0,1},{1,1}},m);
        check({{umax-5,2},{umax-1,3}},{{0,1},{1,2}},m);
        check({{0,998244353},{123456789012345ULL,1}},{{0,1},{7,3}},m);
    }
    // Force all first-round variance residues mod the first NTT prime to
    // vanish in a nonsingleton bucket. The full certificate must not agree.
    U next=o.seed;
    const U mod=sparse_nonnegative_detail::prime_bucket(64,next);
    const U gap=mod*998244353ULL;
    const std::vector<T> a{{0,1},{gap,1},{gap+1,1}}, b{{0,1}};
    check(a,b,M::folded);
    // W may be a zero divisor modulo multiple CRT primes; no prior
    // discriminant residue from a nonunit weight certifies centering.
    check({{0,998244353ULL*2013265921ULL},{mod,1},{mod+1,2}},{{0,1},{1,1}},M::folded);
    auto first=o;
    first.max_folds=1;
    const auto partial=sparse_nonnegative_convolution(a,b,first);
    assert(partial.status==S::work_limit && partial.terms.empty());
    o.max_output=3;
    for(auto m:{M::direct,M::folded,M::dense,M::automatic}) {
        o.method=m;
        const std::vector<T> c{{0,1},{2,1}},d{{0,1},{5,1}};
        const auto r=sparse_nonnegative_convolution(c,d,o);
        assert(r.status==S::output_limit && r.terms.empty());
    }
    o={};o.method=M::folded;o.max_folds=0;
    const auto budget=sparse_nonnegative_convolution(a,b,o);
    assert(budget.status==S::work_limit && budget.terms.empty());
    const std::vector<T> one{{0,umax}}, two{{0,2}}, tail{{2,1}}, bad{{umax,1}}, dup{{0,umax},{0,1}}, none;
    const auto just=sparse_nonnegative_convolution(dup,none);
    assert(just.status==S::exact && just.terms.empty());
    for(const auto& [x,y]:std::vector<std::pair<std::vector<T>,std::vector<T>>>{{one,two},{bad,tail},{dup,tail}}) {
        bool threw=false;
        try { (void)sparse_nonnegative_convolution(x,y); }
        catch(const std::overflow_error&) { threw=true; }
        assert(threw);
    }
    std::cout << "naive exact comparisons " << tested << ", overflow/work/output/collision guards all passed\n";
}
