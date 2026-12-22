#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <random>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using M=SparseNonnegativeMethod;
using S=SparseNonnegativeStatus;
namespace d=eez::fast::sparse_nonnegative_detail;
int main(){
    std::mt19937_64 rng(111190522023ULL);
    std::size_t terms=0,overlap=0;
    unsigned common=0,mixed=0,two=0,three=0,auto_stride=0,auto_mixed=0;
    for(unsigned c=0;c<90;++c){
        const U step=c%3==0?1'000'000'007ULL:c%3==1?1ULL<<43:81921139ULL;
        const U da=c%2?step*3:step,db=c%2?step*5:step;
        constexpr U space=1ULL<<57;
        std::vector<T> a,b;
        const auto construct=[&](std::vector<T>& x,U delta,U extra) {
            for(U h=0;h<4+c%3;++h){
                const U origin=h? h*space+rng()%(space/2048)+extra : 0;
                for(U j=0;j<41+(h+c)%18;++j) if(j<32||rng()%3){
                    U f=1+rng()%11;
                    if(c%3==1)f+=rng()%500'000;
                    if(c%3==2&&h==1&&j==3)f=3'000'000'001;
                    x.push_back({origin+j*delta,f});
                }
            }
            if(c%7==0){
                x.push_back({x.back().exponent-delta+1,3});
                std::sort(x.begin(),x.end(),[](T t,T z){return t.exponent<z.exponent;});
            }
        };
        construct(a,da,0);construct(b,db,7);
        std::map<U,W> sums;
        for(const auto x:a)for(const auto y:b)sums[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
        std::vector<T> expect;
        U mass=0;
        for(const auto& [e,v]:sums){
            assert(v<=(~U(0))-mass);mass+=static_cast<U>(v);expect.push_back({e,static_cast<U>(v)});
        }
        SparseNonnegativeOptions o;o.max_pair_products=0;o.max_dense_span=4096;o.max_transform=1<<17;o.max_folds=32;
        assert(!d::tiled_plan_with_step(a,b,o,o.max_dense_span,1).n);
        const auto selected=d::tiled_plan(a,b,o,o.max_dense_span);
        if(selected.n){
            if(selected.step==step){++auto_stride;if(c%2)++auto_mixed;}
            std::vector<T> trial;
            assert(d::tiled(a,b,selected,o.max_output,trial)==S::exact&&trial==expect);
        }
        // Independently exercise all arithmetic branches even when the
        // production cost gate deliberately prefers the fallback.
        d::TiledPlan p;
        p.a=d::make_tiles(a,512,step);p.b=d::make_tiles(b,512,step);p.step=step;
        std::size_t width=0;
        for(const auto x:p.a)for(const auto y:p.b){
            width=std::max(width,x.span+y.span-1);p.slots+=x.span+y.span-1;
        }
        p.n=std::bit_ceil(width);p.moduli=c%3+1;
        std::vector<T> direct;
        assert(d::tiled(a,b,p,o.max_output,direct)==S::exact&&direct==expect);
        direct.clear();assert(d::tiled(a,b,p,expect.size()-1,direct)==S::output_limit);
        if(c%2)++mixed;else ++common;
        if(p.moduli==2)++two;
        if(p.moduli==3)++three;
        for(std::size_t i=0;i<p.a.size();++i)for(std::size_t j=0;j<p.b.size();++j)for(std::size_t k=i+1;k<p.a.size();++k)
          for(std::size_t l=0;l<p.b.size();++l){
            const U e=p.a[i].origin+p.b[j].origin,f=p.a[k].origin+p.b[l].origin;
            const U ne=(p.a[i].span+p.b[j].span-2)*step,nf=(p.a[k].span+p.b[l].span-2)*step;
            overlap+=!(e+ne<f||f+nf<e);
          }
        // Exact wrapper restoration at the top unsigned exponent.
        const U sa=(~U(0)-expect.back().exponent)/2,sb=(~U(0)-expect.back().exponent)-sa;
        for(auto& x:a)x.exponent+=sa;
        for(auto& x:b)x.exponent+=sb;
        for(auto& x:expect)x.exponent+=sa+sb;
        std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);
        const auto v=sparse_nonnegative_convolution(a,b,o);
        assert(v.status==S::exact&&v.terms==expect);
        terms+=expect.size();
    }
    assert(common==45&&mixed==45&&two==30&&three==30&&overlap>0&&auto_stride>=30&&auto_mixed>=10);
    std::cout<<"90 exact strided auto/kernel cases, "<<terms<<" restored coefficients, "<<overlap
             <<" intersecting interval pairs, 45 mixed cadence, 30/30/30 CRT tier, u64 endpoint/cap exact; auto detected "<<auto_stride<<" / mixed "<<auto_mixed<<'\n';
}
