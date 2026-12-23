// Directly measures the deterministic interpolation fallback, not automatic dispatch.
// Reproducible on the previous baseline (2db9e444) with the same source and flags:
// g++ -O3 -std=c++20 -I. benchmarks/sparse_nonnegative_interpolation.cpp -o bench
// ./bench [scattered|product|proth] [candidate_count=200000] [seed=19]
#include "fast/convolution/detail/SparseSupportLifting.hpp"
#include <algorithm>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using U=std::uint64_t;
struct Term { U exponent,coefficient; bool operator==(const Term&) const=default; };
}
int main(int argc,char** argv) {
    const std::string mode=argc>1?argv[1]:"scattered";
    const std::size_t n=argc>2?std::stoull(argv[2]):200000;
    if(n<8 || n>1000000)throw std::invalid_argument("choose 8..1000000 candidates");
    const U seed=argc>3?std::stoull(argv[3]):19; std::mt19937_64 rng(seed);
    std::vector<Term> a,b,expected;std::vector<U> keys;
    if(mode=="scattered" || mode=="proth") {
        // Each positive exponent has two positive and two spurious candidates.
        // The proth variant's span is UINT64_MAX, so the 64-bit field is ineligible.
        U pos=U(1)<<63; const std::size_t groups=n/4;
        for(std::size_t i=0;i<groups;++i) {
            pos+=4+rng()%10000000;
            U key=pos;
            if(mode=="proth" && !i)key=0;
            if(mode=="proth" && i+1==groups)key=std::numeric_limits<U>::max()-3;
            const U c=1+rng()%10000000;
            a.push_back({key,c});
            keys.insert(keys.end(),{key,key+1,key+2,key+3});
            expected.push_back({key,4*c}); expected.push_back({key+1,3*c});
        }
        b={{0,4},{1,3}};
    } else if(mode=="product") {
        const std::size_t na=n/2,nb=n-na+1; const U delta=123456789;
        for(std::size_t i=0;i<na;++i)a.push_back({(U(1)<<58)+i*delta,1+rng()%155});
        for(std::size_t i=0;i<nb;++i)b.push_back({i*delta,1});
        U rolling=0;
        for(std::size_t i=0;i<n;++i) {
            if(i<na) rolling+=a[i].coefficient;
            if(i>=nb)rolling-=a[i-nb].coefficient;
            const U key=(U(1)<<58)+i*delta; keys.push_back(key);expected.push_back({key,rolling});
        }
    } else throw std::invalid_argument("unknown workload");
    const auto start=std::clock();
    const auto result=eez::fast::sparse_lift_detail::interpolate(a,b,keys);
    const auto finish=std::clock();
    if(result!=expected)throw std::runtime_error("incorrect interpolation");
    U digest=17;for(auto t:result)digest=digest*0x9e3779b97f4a7c15ULL+17*t.exponent+t.coefficient;
    std::cout<<mode<<" K="<<keys.size()<<" T="<<result.size()<<" seed="<<seed
             <<" cpu_s="<<std::fixed<<std::setprecision(6)<<double(finish-start)/CLOCKS_PER_SEC
             <<" checksum="<<digest<<'\n';
}
