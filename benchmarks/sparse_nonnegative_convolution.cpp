#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>
using namespace eez::fast;
using T=SparseNonnegativeTerm;
using U=std::uint64_t;
using C=std::chrono::steady_clock;
using M=SparseNonnegativeMethod;
using S=SparseNonnegativeStatus;

// Return a closed-form overlap count in a linear convolution of ones.
U overlap(U i,U n) { return i<n ? i+1 : 2*n-1-i; }
const char* name(M m) {
    if(m==M::direct)return "direct";
    if(m==M::dense)return "dense";
    if(m==M::folded)return "folded";
    return "auto";
}
template<class Check>
void run(std::string_view label,const std::vector<T>& a,const std::vector<T>& b,
         SparseNonnegativeOptions o,Check check) {
    const auto t=C::now();
    const auto r=sparse_nonnegative_convolution(a,b,o);
    const double sec=std::chrono::duration<double>(C::now()-t).count();
    check(r);
    std::cout<<label<<" nA="<<a.size()<<" nB="<<b.size()<<" t="<<r.terms.size()
             <<" method="<<name(r.method)<<" folds="<<r.folds<<" ntt="<<r.largest_transform
             <<" status="<<static_cast<int>(r.status)<<" s="<<std::setprecision(5)<<sec<<"\n"<<std::flush;
}
int main(int argc,char** argv) {
    const std::string_view only=argc>1?argv[1]:"all";
    const bool general=only=="general" || only=="general-forced";
    if(general) {
        constexpr U a1=123456789000000003ULL,a2=123456789011ULL,a3=10000019ULL;
        constexpr U n1=24,n2=31,n3=35;
        std::vector<T> u,v;
        for(U i=0;i<n1;++i)for(U j=0;j<n2;++j)for(U k=0;k<n3;++k) {
            u.push_back({i*a1+j*a2+k*a3,1});v.push_back({i*a1+j*a2+k*a3+7,1+k%5});
        }
        SparseNonnegativeOptions gen;if(only=="general-forced")gen.method=M::folded;
        run("wide uncompressed three-digit product",u,v,gen,[](const auto& r) {
            if(r.status==S::work_limit)return;
            assert(r.status==S::exact && r.terms.size()==(2*n1-1)*(2*n2-1)*(2*n3-1));
            std::size_t at=0;
            for(U i=0;i<2*n1-1;++i)for(U j=0;j<2*n2-1;++j)for(U k=0;k<2*n3-1;++k) {
                U wt=0;for(U a=0;a<n3;++a)if(k>=a&&k-a<n3)wt+=1+(k-a)%5;
                assert((r.terms[at++]==T{7+i*a1+j*a2+k*a3,overlap(i,n1)*overlap(j,n2)*wt}));
            }
        });
        return 0;
    }
    const U n=100'000;
    std::mt19937_64 rng(20261223);
    std::vector<T> a,b;
    for(U i=0;i<n;++i){a.push_back({i,1});b.push_back({i,1});}
    const auto triangular=[&](const auto& r){assert(r.status==S::exact && r.terms.size()==2*n-1);
        for(U i=0;i<2*n-1;++i)assert((r.terms[i]==T{i,overlap(i,n)}));};
    if(argc==1)for(int rep=0;rep<3;++rep) {
        run("compact",a,b,{},triangular);
        std::vector<U> x(n,1),y(n,1);
        const auto t=C::now();const auto z=convolution_wrap_u64(x,y);
        const double sec=std::chrono::duration<double>(C::now()-t).count();
        for(U i=0;i<2*n-1;++i)assert(z[i]==overlap(i,n));
        std::cout<<"existing Convolution64 compact s="<<sec<<"\n";
    }
    if(argc==1) {
        auto ax=a,bx=b;
        for(auto& t:ax)t.coefficient=10000;
        for(auto& t:bx)t.coefficient=1000;
        run("wide coefficients, compact exponents",ax,bx,{},[&](const auto& r){
            assert(r.status==S::exact&&r.terms.size()==2*n-1);
            for(U i=0;i<2*n-1;++i)assert((r.terms[i]==T{i,overlap(i,n)*10'000'000ULL}));});
        const U base=123456789123456ULL, step=1'000'000'007ULL;
        for(auto& t:ax){t.exponent=base+t.exponent*step;t.coefficient=1;}
        for(auto& t:bx){t.exponent=t.exponent*step;t.coefficient=1;}
        std::shuffle(ax.begin(),ax.end(),rng);
        run("wide affine",ax,bx,{},[&](const auto& r){assert(r.status==S::exact &&r.terms.size()==2*n-1);
            for(U i=0;i<2*n-1;++i)assert((r.terms[i]==T{base+i*step,overlap(i,n)}));});
        std::vector<T> spikes;
        for(U i=0;i<200'000;++i)spikes.push_back({i*999'983'059ULL+rng()%100,1});
        std::shuffle(spikes.begin(),spikes.end(),rng);
        run("wide singleton",spikes,{{17,7}},{},[](const auto& r) {
            assert(r.status==S::exact&&r.terms.size()==200'000);
            for(const auto x:r.terms)assert(x.coefficient==7);
        });
        std::vector<T> u,v;
        for(U i=0;i<400;++i)u.push_back({i*1'000'000'000'033ULL,1});
        for(U j=0;j<500;++j)v.push_back({j*1'000'003ULL+7,2});
        run("wide sparse pair product",u,v,{},[](const auto& r){
            assert(r.status==S::exact&&r.terms.size()==200'000);
            for(const auto x:r.terms)assert(x.coefficient==2);
        });
        std::vector<T> rr,sr;
        for(U i=0;i<400;++i)rr.push_back({i*1'000'000'000'000ULL+rng()%100'000'000'000ULL,1+rng()%7});
        for(U j=0;j<500;++j)sr.push_back({j*10000+rng()%9999,1+rng()%7});
        std::shuffle(rr.begin(),rr.end(),rng);std::shuffle(sr.begin(),sr.end(),rng);
        std::vector<T> expect;
        for(const auto a:rr)for(const auto b:sr)expect.push_back({a.exponent+b.exponent,a.coefficient*b.coefficient});
        std::sort(expect.begin(),expect.end(),[](T x,T y){return x.exponent<y.exponent;});
        run("wide independently jittered supports",rr,sr,{},[&](const auto& r){
            assert(r.status==S::exact && r.terms==expect);
        });
        SparseNonnegativeOptions small;small.max_output=1000;
        run("output lower bound exceeds limit",a,b,small,[](const auto& r){assert(r.status==S::output_limit);});
    }
    const U d=12'345'678'900'019ULL, e=10'000'019ULL;
    for(const U rows : {30ULL,100ULL}) {
        const U cols=rows==30 ? 150 : 500;
        std::vector<T> u,v;
        for(U i=0;i<rows;++i)for(U j=0;j<cols;++j) { u.push_back({i*d+j*e,1});v.push_back({i*d+j*e+11,1}); }
        const auto grid=[&](const auto& r) {
            if(r.status==S::work_limit)return; // explicitly label exhausted folds
            assert(r.status==S::exact&&r.terms.size()== (2*rows-1)*(2*cols-1));
            std::size_t k=0;
            for(U i=0;i<2*rows-1;++i)for(U j=0;j<2*cols-1;++j)
                assert((r.terms[k++]==T{11+i*d+j*e,overlap(i,rows)*overlap(j,cols)}));
        };
        if(argc==1)run("wide two-digit product",u,v,{},grid);
        if(rows==30 || argc>1) {
            SparseNonnegativeOptions o;o.method=M::folded;o.max_folds=16;
            run("forced exact fold on wide grid",u,v,o,grid);
        }
    }
}
