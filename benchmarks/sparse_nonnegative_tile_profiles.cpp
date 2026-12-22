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
#include <span>
#include <string_view>
#include <vector>
using namespace eez::fast;
using T=SparseNonnegativeTerm;
using U=std::uint64_t;
using M=SparseNonnegativeMethod;
using S=SparseNonnegativeStatus;
using W=__uint128_t;

struct Test { std::vector<T> a,b,expected; };
void normalize(std::vector<T>& xs) {
    std::sort(xs.begin(),xs.end(),[](const auto& a,const auto& b){return a.exponent<b.exponent;});
    std::size_t k=0;
    for (T x:xs) {
        if(k&&xs[k-1].exponent==x.exponent)xs[k-1].coefficient+=x.coefficient;
        else xs[k++]=x;
    }
    xs.resize(k);
}
Test independent_clusters(bool heavy,U seed,U stride) {
    constexpr U block=1ULL<<54;
    constexpr int na=28,nb=24,L=149;
    std::mt19937_64 rng(seed);
    Test t; std::vector<U> basesA,basesB;
    std::vector<std::vector<U>> A,B;
    const auto make=[&](int n,std::vector<T>& x,std::vector<U>& bases,std::vector<std::vector<U>>& rows) {
        std::vector<U> coord;
        for(U i=0;i<126;++i)coord.push_back(i);
        std::shuffle(coord.begin(),coord.end(),rng);
        coord.resize(n); std::sort(coord.begin(),coord.end());
        for(U i:coord) {
            bases.push_back(i*block+rng()%(block/8));
            rows.emplace_back();
            auto& row=rows.back(); U z=0;
            for(int j=0;j<L;++j){
                if(!(j&1))z=1+rng()%(heavy?1'950'000:13);
                const U c=(j&1)?(heavy?1'950'001:14)-z:z;
                row.push_back(c);
                x.push_back({bases.back()+static_cast<U>(j)*stride,c});
            }
        }
        std::shuffle(x.begin(),x.end(),rng);
    };
    make(na,t.a,basesA,A);make(nb,t.b,basesB,B);
    // Independent block-local quadratic oracle; then merge exact contributions.
    for(int i=0;i<na;++i)for(int j=0;j<nb;++j){
        std::vector<U> z(2*L-1);
        for(int p=0;p<L;++p)for(int q=0;q<L;++q)z[p+q]+=A[i][p]*B[j][q];
        for(int p=0;p<2*L-1;++p)t.expected.push_back({basesA[i]+basesB[j]+static_cast<U>(p)*stride,z[p]});
    }
    normalize(t.expected);
    assert(t.expected.size()==na*nb*(2*L-1));
    U sumA=0,sumB=0;
    for(auto x:t.a)sumA+=x.coefficient;
    for(auto x:t.b)sumB+=x.coefficient;
    assert(W(sumA)*sumB<=~U(0));
    return t;
}
Test aligned_holes(bool prior_prime) {
    constexpr U n=50'000;
    const U g=prior_prime ? 215681ULL*150000001ULL : (1ULL<<44);
    assert(W(2*n)*g<=~U(0));
    Test t;
    for(U i=0;i<n;++i){t.a.push_back({i*g,1});t.b.push_back({i*g,1});}
    t.a.push_back({7*g+1,5});t.b.push_back({13*g+3,3});
    for(U i=0;i<2*n-1;++i)t.expected.push_back({i*g,i<n?i+1:2*n-1-i});
    for(U j=0;j<n;++j){t.expected.push_back({(7+j)*g+1,5});t.expected.push_back({(13+j)*g+3,3});}
    t.expected.push_back({20*g+4,15});
    normalize(t.expected);
    assert(t.expected.size()==200'000);
    return t;
}
Test scatter(U seed) {
    const U a_step=1'000'000'000'000'000ULL,b_step=500'000'033ULL;
    std::mt19937_64 rng(seed);
    Test t;
    for(U i=0;i<430;++i)t.a.push_back({i*a_step+rng()%(a_step/8),1+rng()%17});
    for(U i=0;i<460;++i)t.b.push_back({i*b_step+rng()%(b_step/4),1+rng()%19});
    for(T a:t.a)for(T b:t.b)t.expected.push_back({a.exponent+b.exponent,a.coefficient*b.coefficient});
    normalize(t.expected);
    assert(t.expected.size()==430*460);
    std::shuffle(t.a.begin(),t.a.end(),rng);std::shuffle(t.b.begin(),t.b.end(),rng);
    return t;
}
Test repeated(bool heavy,bool strided,U seed){
    constexpr U L=11,P=1ULL<<54;
    constexpr unsigned sizes[2]={100,95};
    const U stride=strided ? 1'000'000'007ULL : 1;
    Test t;std::array<std::vector<U>,2> e,w;
    std::mt19937_64 rng(seed);
    for(unsigned side=0;side<2;++side){
        auto& x=side?t.b:t.a;
        std::vector<U> coarse;
        for(U i=0;i<126;++i)coarse.push_back(i);
        std::shuffle(coarse.begin(),coarse.end(),rng);coarse.resize(sizes[side]);
        std::sort(coarse.begin(),coarse.end());
        for(unsigned i=0;i<coarse.size();++i){
            const U base=coarse[i]*P+rng()%(P/8),f=i==0?1:(heavy&&i==1?300'000'007:2+rng()%413);
            e[side].push_back(base);w[side].push_back(f);
            for(U k=0;k<L;++k)x.push_back({base+k*stride,f});
        }
        std::shuffle(x.begin(),x.end(),rng);
    }
    for(unsigned i=0;i<sizes[0];++i)for(unsigned j=0;j<sizes[1];++j)for(U k=0;k<2*L-1;++k)
      t.expected.push_back({e[0][i]+e[1][j]+k*stride,w[0][i]*w[1][j]*(k<L?k+1:2*L-1-k)});
    normalize(t.expected);assert(t.expected.size()==sizes[0]*sizes[1]*(2*L-1));
    return t;
}
int main(int argc,char** argv) {
    const std::string_view name=argc>=2?argv[1]:"jitter";
    const U seed=argc>=3?std::strtoull(argv[2],nullptr,10):202612230017ULL;
    SparseNonnegativeOptions o;
    o.method=name=="dyadbad"||name=="primebad"?M::folded:M::automatic;
    if(name=="scatter")o.max_pair_products=0;
    auto t=name=="profile"||name=="profile-stride"||name=="profile-light"?repeated(name!="profile-light",name=="profile-stride",seed):name=="dyadbad"||name=="primebad"?aligned_holes(name=="primebad"):name=="scatter"?scatter(seed):independent_clusters(name=="mass"||name=="stride-mass",seed,name=="stride"||name=="stride-mass"?1000000007ULL:1);
    auto start=std::chrono::steady_clock::now();
    auto r=sparse_nonnegative_convolution(t.a,t.b,o);
    const double sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if (r.status != S::exact || r.terms != t.expected) {
        std::cerr << "result not exact or mismatched\n";
        return 1;
    }
    std::cout<<name<<" seed="<<seed<<" nA="<<t.a.size()<<" nB="<<t.b.size()<<" t="<<t.expected.size()<<" found="<<r.terms.size()
             <<" route="<<static_cast<int>(r.method)<<" folds="<<r.folds<<" ntt="<<r.largest_transform<<" status="<<static_cast<int>(r.status)<<" s="<<std::setprecision(8)<<sec<<"\n";
}
