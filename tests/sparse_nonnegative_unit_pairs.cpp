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
    const bool square=a==b;
    std::vector<bool> diagonal(m);
    if(square)for(const auto t:a)diagonal[(2*t.exponent)%m]=true;
    const auto f=square?d::build_retained_fold<true>(a,b,a.size(),b.size(),m,512,
                                      a.back().exponent+b.back().exponent,a.size()*b.size(),{},true,nullptr,true)
                       :d::build_retained_fold(a,b,a.size(),b.size(),m,512,
                                      a.back().exponent+b.back().exponent,a.size()*b.size(),{},false,nullptr,true);
    for(U h=0;h<m;++h){
        const auto x=square?f.guess_unit<true>(h,f.row(h)):f.guess_unit(h,f.row(h));
        V got;
        if(x.term.coefficient)got.push_back(x.term);
        if(x.other.coefficient)got.push_back(x.other);
        const auto& ref=bucket[h];
        if(!got.empty())assert(got==ref);
        U wt=0;
        const U atom=square&&!diagonal[h]?2:1;
        assert(f.atom_step(h)==atom);
        for(auto t:ref){assert(t.coefficient%atom==0);wt+=t.coefficient;}
        if(wt&&wt<=2*atom)assert(got==ref);
        if(got.size()==2){
            const auto legacy=square?f.guess<true>(h):f.guess(h);
            assert(!legacy.term.coefficient); // never count a pair in the legacy schedule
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
static void weighted_exception_cases(){
    using Status=SparseNonnegativeStatus;
    using Method=SparseNonnegativeMethod;
    std::mt19937_64 rng(202612230875ULL);
    for(bool square:{false,true}){
        constexpr U n=83;
        V a{{0,1}},b;
        for(U i=1;i<n;++i)a.push_back({(i<<47)+(rng()%(U(1)<<47)),1});
        a.front().coefficient=(U(1)<<32)-n;
        b=a;
        if(!square){
            b.front().coefficient=1;
            b.back().coefficient=(U(1)<<32)-n;
            ++b.back().exponent;
        }
        const U sum=(U(1)<<32)-1;
        const auto want=brute(a,b);
        SparseNonnegativeOptions o;
        o.max_dense_span=0;o.max_folds=24;
        o.max_pair_products=2*n-1;
        SparseNonnegativeResult untouched;
        assert(!d::folded_weight_exceptions(a,b,sum,sum,o,untouched));
        assert(untouched.terms.empty()&&!untouched.folds);
        o.max_pair_products=2*n;
        SparseNonnegativeResult selected;
        assert(d::folded_weight_exceptions(a,b,sum,sum,o,selected));
        assert(selected.status==Status::exact&&selected.terms==want);
        const auto p=sparse_nonnegative_convolution(a,b,o);
        assert(p.status==Status::exact&&p.terms==want&&p.method==Method::folded);
        o.max_output=want.size()-1;
        const auto limit=sparse_nonnegative_convolution(a,b,o);
        assert(limit.status==Status::output_limit&&limit.terms.empty());
        o.method=Method::folded;
        assert(!d::folded_weight_exceptions(a,b,sum,sum,o,untouched));
    }
}
int main(){
    guard_boundary();
    weighted_exception_cases();
    constexpr U max=std::numeric_limits<U>::max();
    for(U m:{179,193,199,211}){
        const U e=max-max%m;
        check({{0,1}},{{0,1},{e,1}},m);
        check({{0,1}},{{0,1},{e-m,1}},m);
        check({{0,1}},{{max%m+1,1},{e-m+max%m+1,1}},m);
        check({{0,1},{1,1}},{{0,1},{1,1}},m);
        check({{0,1},{m,1}},{{0,1},{m,1}},m);
        const U right=max/2;
        const V wide_square{{0,1},{3,1},{right-m,1},{right,1}};
        check(wide_square,wide_square,m);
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
    for(int t=0;t<200;++t){
        V a;
        for(std::size_t i=0,n=20+rng()%40;i<n;++i)a.push_back({rng()%((U(1)<<62)-1),1});
        std::sort(a.begin(),a.end(),d::by_exponent);
        a.erase(std::unique(a.begin(),a.end()),a.end());
        check(a,a,179+t%2*14);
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
