#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <random>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;using W=__uint128_t;using T=SparseNonnegativeTerm;using S=SparseNonnegativeStatus;
namespace d=sparse_nonnegative_detail;
int main(){
    // Independent wide arithmetic checks, not a same-implementation oracle.
    std::mt19937_64 h(0x840f1c22449d1792ULL);
    std::size_t residues=0;
    for(const auto& f:d::fields)for(unsigned i=0;i<40'000;++i){
        const U x=i%7?h():(~U(0))-i;
        const W w=i%9?W(h())<<64|x:(~W(0))-i;
        assert(f.reduce(x)==x%f.p&&f.reduce_w(w)==w%f.p);++residues;
    }
    for(unsigned i=0;i<150'000;++i){
        const std::size_t m=i%19 ? 1+h()%((1<<23)-1) : std::size_t(1)<<(i%24);
        const U x=i%3?h():(~U(0))-i;
        assert(d::FoldBuckets(m)(x)==x%m);++residues;
    }
    W range=1;std::size_t lifts=0,saturated_lifts=0;
    for(const auto& f:d::fields){
        const bool saturated=range>d::wmax/f.p;
        const U inv=d::modpow(static_cast<U>(range%f.p),f.p-2,f.p);
        for(unsigned i=0;i<12'000;++i){
            const W old=(W(h())<<64|h())%range;
            const W lim=(d::wmax-old)/range;
            const U digit=h()%(lim>=W(f.p)-1 ? f.p : static_cast<U>(lim)+1);
            const W expect=old+range*digit;
            W x=old;
            d::lift_crt(x,range,static_cast<U>(expect%f.p),f,inv,saturated);
            assert(x==expect);++lifts;saturated_lifts+=saturated;
        }
        if(saturated)break;
        range*=f.p;
    }
    assert(saturated_lifts==12'000);

    std::mt19937_64 g(20261223190007ULL);
    for(unsigned k=0;k<2400;++k){
        SparseNonnegativeOptions o;
        o.method=SparseNonnegativeMethod::folded;
        o.seed=k%3?g():o.seed;
        o.max_folds=k%17;
        o.max_transform=std::size_t(1)<<(6+k%7);
        o.max_output=k%17==0?k%57:5000;
        std::vector<T>a(1+g()%24),b(1+g()%18);
        const U mask=(1ULL<<60)-1;
        if(k%6==0){
            for(T& t:a)t={g()&mask,1+g()%200};
            for(T& t:b)t={g()&mask,1+g()%300};
        } else if(k%6==1) {
            U seed=o.seed;const U m=d::prime_bucket(64,seed);
            for(T& t:a)t={m*(1+g()%50)*998244353ULL+(g()%5),g()%99};
            for(T& t:b)t={m*(1+g()%55)*2013265921ULL+(g()%7),g()%99};
        } else if(k%6==2) {
            a={{0,998244353ULL*2013265921ULL},{(1ULL<<61)+k,1},{(1ULL<<61)+k+35,2}};
            b={{0,1},{k%31+1,1}};
        } else if(k%6==3) {
            a={{UINT64_MAX-1000,1},{UINT64_MAX-720,1},{UINT64_MAX-499,3},{UINT64_MAX-140,4}};
            b={{0,1},{40,2},{140,1}};
        } else if(k%6==4) {
            for(T& t:a)t={g()%70,g()%3};
            for(T& t:b)t={g()%95,g()%4};
        } else {
            a={{0,1ULL<<61},{(1ULL<<62)+k,1},{(1ULL<<62)+k+3,1}};
            b={{0,1},{7,4}};
        }
        std::shuffle(a.begin(),a.end(),g);std::shuffle(b.begin(),b.end(),g);
        std::map<U,W> accum;
        for(const auto x:a)for(const auto y:b)if(x.coefficient&&y.coefficient)
            accum[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
        const auto r=sparse_nonnegative_convolution(a,b,o);
        if(r.status==S::exact){
            assert(r.terms.size()==accum.size());
            std::size_t i=0;
            for(auto [e,c]:accum){assert(r.terms[i].exponent==e&&r.terms[i].coefficient==c);++i;}
        }else{
            assert(r.terms.empty());
            if(r.status==S::output_limit)assert(accum.size()>o.max_output);
        }

    }
    std::cout<<"Exact folded checks 2400, residue pairs "<<residues
             <<", CRT lifts "<<lifts<<", final saturated lifts "<<saturated_lifts<<"\n";
}
