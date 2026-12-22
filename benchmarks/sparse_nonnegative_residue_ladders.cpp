#include "fast/convolution/SparseNonnegativeConvolution.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>

using namespace eez::fast;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using V=std::vector<T>;

struct Fixture {V a,b,want;};
static Fixture make(std::string_view mode,U seed){
    std::mt19937_64 rng(seed);
    const bool triple=mode=="triple";
    const bool clean=mode=="clean";
    const bool high=mode=="mass";
    const unsigned groups=clean?1:triple?3:2;
    const U n=clean?100'000:triple?11'111:25'000;
    const U d=clean?1:mode=="wide"?94'700'000'001'329ULL:1'000'000'007ULL;
    assert(W(d)*2*n<~U(0));
    const std::array<U,3> ra{0,7*(d/10)+23,3*(d/10)+17};
    const std::array<U,3> rb{0,6*(d/10)+71,8*(d/10)+13};
    const std::array<U,3> wa{high?55'011ULL:1,high?54'989ULL:2,3};
    const std::array<U,3> wb{high?50'021ULL:1,high?49'993ULL:7,11};
    Fixture f;
    const U shift=rng()%(d+1);
    for (unsigned r=0;r<groups;++r)
        for (U i=0;i<n;++i) {
            f.a.push_back({ra[r]+i*d,wa[r]});
            f.b.push_back({shift+rb[r]+i*d,wb[r]});
        }
    for(unsigned a=0;a<groups;++a)for(unsigned b=0;b<groups;++b)
        for(U i=0;i<2*n-1;++i)
            f.want.push_back({shift+ra[a]+rb[b]+i*d,wa[a]*wb[b]*(i<n?i+1:2*n-1-i)});
    std::shuffle(f.a.begin(),f.a.end(),rng);
    std::shuffle(f.b.begin(),f.b.end(),rng);
    std::sort(f.want.begin(),f.want.end(),[](T a,T b){return a.exponent<b.exponent;});
    std::size_t k=0;
    W sum=0;
    for(T t:f.want){
        if(k&&f.want[k-1].exponent==t.exponent)f.want[k-1].coefficient+=t.coefficient;
        else f.want[k++]=t;
        sum+=t.coefficient;
    }
    f.want.resize(k);
    assert(sum<=~U(0));
    return f;
}

int main(int argc,char** argv){
    const auto mode=argc>1?std::string_view(argv[1]):"carry";
    const U seed=argc>2?std::strtoull(argv[2],nullptr,10):202612230321ULL;
    auto f=make(mode,seed);
    SparseNonnegativeOptions options;
    if(argc>3&&std::string_view(argv[3])=="fold")options.method=SparseNonnegativeMethod::folded;
    const auto start=std::chrono::steady_clock::now();
    const auto r=sparse_nonnegative_convolution(f.a,f.b,options);
    const double elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if(r.status!=SparseNonnegativeStatus::exact||r.terms!=f.want){std::cerr<<"mismatch\n";return 1;}
    std::cout<<mode<<" seed="<<seed<<" n="<<f.a.size()<<" t="<<f.want.size()<<" status="<<int(r.status)
             <<" route="<<int(r.method)<<" folds="<<r.folds<<" s="<<std::setprecision(8)<<elapsed<<'\n';
}
