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

static void merge(V& xs){
    std::sort(xs.begin(),xs.end(),[](T a,T b){return a.exponent<b.exponent;});
    std::size_t k=0;
    W sum=0;
    for(T t:xs){
        sum+=t.coefficient;
        if(k&&xs[k-1].exponent==t.exponent)xs[k-1].coefficient+=t.coefficient;
        else xs[k++]=t;
    }
    assert(sum<=~U(0));
    xs.resize(k);
}

int main(int argc,char** argv){
    auto name=argc>1?std::string_view(argv[1]):"repeat";
    const U seed=argc>2?std::strtoull(argv[2],nullptr,10):202612230506ULL;
    std::mt19937_64 rng(seed);
    const U period=name=="far"?42'416'700'000'000'107ULL:17'241'579'181'325'237ULL;
    const U na=name=="far"?161:171,nb=name=="far"?153:167;
    const std::array<U,3> pa{0,period/10*3+173+rng()%10'000,period/10*7+101+rng()%10'000};
    const std::array<U,3> pb{0,period/10*4+197+rng()%10'000,period/10*8+619+rng()%10'000};
    const auto shape=[](bool side){
        V sh;
        for(U i=0;i<32;++i)
            if(i%9!=3+U(side))
                sh.push_back({i,1+(i*3+U(side))%5});
        return sh;
    };
    const V s0=shape(false),s1=shape(true);
    V a,b,ah,bh;
    const auto make=[&](V& out,V& up,const V& sh,const auto& ps,U n){
        for(U t=0;t<n;++t)for(U p:ps){
            const U origin=p+t*period;
            const U f=name=="mass"&&t==4&&p==ps[1]?17'000'003:1+rng()%35;
            up.push_back({origin,f});
            for(T x:sh)out.push_back({origin+x.exponent,f*x.coefficient});
        }
    };
    // Different peak phase floors; the only repetition proof is full shape equality.
    make(a,ah,s0,pa,na);
    make(b,bh,s1,pb,nb);
    V high,low,want;
    for(T x:ah)for(T y:bh)high.push_back({x.exponent+y.exponent,x.coefficient*y.coefficient});
    for(T x:s0)for(T y:s1)low.push_back({x.exponent+y.exponent,x.coefficient*y.coefficient});
    merge(high);merge(low);
    for(T x:high)for(T y:low)want.push_back({x.exponent+y.exponent,x.coefficient*y.coefficient});
    if(name=="different"){
        ++a[15].coefficient;
        for(T y:b)want.push_back({a[15].exponent+y.exponent,y.coefficient});
    }
    merge(want);
    std::shuffle(a.begin(),a.end(),rng);
    std::shuffle(b.begin(),b.end(),rng);
    SparseNonnegativeOptions opt;
    if(argc>3&&std::string_view(argv[3])=="fold")opt.method=SparseNonnegativeMethod::folded;
    const auto start=std::chrono::steady_clock::now();
    const auto result=sparse_nonnegative_convolution(a,b,opt);
    const double sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if(result.status!=SparseNonnegativeStatus::exact||result.terms!=want)std::abort();
    std::cout<<name<<" seed="<<seed<<" nA="<<a.size()<<" nB="<<b.size()<<" t="<<want.size()
             <<" status="<<int(result.status)<<" route="<<int(result.method)<<" folds="<<result.folds
             <<" s="<<std::setprecision(8)<<sec<<'\n';
}
