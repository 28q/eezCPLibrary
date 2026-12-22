#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <random>
#include <vector>
#include <iostream>

using namespace eez::fast;
namespace d=eez::fast::sparse_nonnegative_detail;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using V=std::vector<T>;

static V brute(const V& a,const V& b){
    std::map<U,U> ans;
    for(auto x:a)for(auto y:b)ans[x.exponent+y.exponent]+=x.coefficient*y.coefficient;
    V out;
    for(auto [e,c]:ans)out.push_back({e,c});
    return out;
}
static std::size_t buckets=0,splits=0,halves=0,exact=0,terms=0;
static void check(const V& a,const V& b,U m){
    auto want=brute(a,b);
    std::vector<V> bucket(m);
    for(auto t:want)bucket[t.exponent%m].push_back(t);
    auto f=d::build_retained_fold(a,b,a.size(),b.size(),m,512,a.back().exponent+b.back().exponent,
                                  a.size()*b.size(),{},a==b,nullptr,true);
    for(U h=0;h<m;++h){
        const auto x=f.guess_unit(h,f.row(h));
        V got;
        if(x.term.coefficient)got.push_back(x.term);
        if(x.other.coefficient)got.push_back(x.other);
        const auto& ref=bucket[h];
        if(!got.empty())assert(got==ref);
        U wt=0;
        for(auto t:ref)wt+=t.coefficient;
        if(wt&&wt<=2)assert(got==ref);
        if(got.size()==2){
            assert(!f.guess(h).term.coefficient); // never count a pair in the legacy schedule
            ++splits;
            halves+=((got[0].exponent/m+got[1].exponent/m)&1)!=0;
        }
        ++buckets;
    }
}
static void guard_boundary(){
    assert(d::use_unit_pair_recovery(80,70,80,70,1400));
    assert(!d::use_unit_pair_recovery(80,70,80,70,1399));
    assert(!d::use_unit_pair_recovery(80,70,81,70,1400));
    assert(!d::use_unit_pair_recovery(80,80,80,80,6400,true));
    constexpr auto max_size=std::numeric_limits<std::size_t>::max();
    assert(!d::use_unit_pair_recovery(max_size,max_size,max_size,max_size,max_size));
    V a,b;
    for(U i=0;i<80;++i)a.push_back({i*(U(1)<<51),7});
    for(U i=0;i<70;++i)b.push_back({i*(U(1)<<51),11});
    const auto want=brute(a,b);
    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;
    for(std::size_t cap:{1399,1400}){
        o.max_output=cap;
        const auto got=sparse_nonnegative_convolution(a,b,o);
        assert(got.status==SparseNonnegativeStatus::exact&&got.terms==want);
    }
}
int main(){
    guard_boundary();
    constexpr U max=std::numeric_limits<U>::max();
    for(U m:{179,193,199,211}){
        const U e=max-max%m;
        check({{0,1}},{{0,1},{e,1}},m);
        check({{0,1}},{{0,1},{e-m,1}},m);
        check({{0,1}},{{max%m+1,1},{e-m+max%m+1,1}},m);
        check({{0,1},{1,1}},{{0,1},{1,1}},m);
        check({{0,1},{m,1}},{{0,1},{m,1}},m);
        check({{0,1},{1,1}},{{0,1},{m+1,1},{m*2+2,1}},m);
    }
    std::mt19937_64 rng(202612239911);
    for(int t=0;t<310;++t){
        const U m=179+t%2*14;
        V a{{0,1}},b;
        for(U j=0;j<145;++j){
            const U hi=max/m-1;
            const U q=j%5==0?hi-(rng()%8):rng()%hi;
            const U h=(j<80?j/2:rng()%m);
            b.push_back({q*m+h,1});
        }
        std::sort(b.begin(),b.end(),d::by_exponent);
        b.erase(std::unique(b.begin(),b.end()),b.end());
        check(a,b,m);
    }
    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;o.max_pair_products=0;o.max_transform=1u<<15;o.max_folds=20;
    for(int k=0;k<142;++k){
        V a,b;
        for(U j=0,n=31+rng()%60;j<n;++j)a.push_back({rng()%((U(1)<<62)-1),1});
        for(U j=0,n=31+rng()%60;j<n;++j)b.push_back({rng()%((U(1)<<62)-1),1});
        if(k%14==0)b=a;
        if(k%9==4){
            // Exposure through normalization rather than only literal input 1s.
            const auto aa=a;
            for(auto& x:a)x.coefficient=12;
            for(auto x:aa)a.push_back({x.exponent,5});
            for(auto& x:b)x.coefficient=31;
        }
        const auto want=brute(a,b);
        const auto got=sparse_nonnegative_convolution(a,b,o);
        assert(got.status==SparseNonnegativeStatus::exact&&got.terms==want);
        ++exact;terms+=want.size();
        if(k%14==1){
            auto cap=o;cap.max_output=want.size()-1;
            const auto lim=sparse_nonnegative_convolution(a,b,cap);
            assert(lim.status==SparseNonnegativeStatus::output_limit&&lim.terms.empty());
        }
    }
    std::cout<<"unit exact "<<buckets<<" buckets / "<<splits<<" split / "<<halves
             <<" odd-center; "<<exact<<" public / "<<terms<<" terms\n";
}
