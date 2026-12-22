#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace eez::fast;
using namespace eez::fast::bounded_monotone_min_plus_detail;
namespace vd=eez::fast::bounded_monotone_min_plus_detail::value_dual_detail;
using V=std::vector<std::int64_t>;
Values brute(Span a,Span b){
    Values c(a.size()+b.size()-1,I(1)<<110);
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)c[i+j]=std::min(c[i+j],I(a[i])+b[j]);
    return c;
}
int main(){
    std::mt19937_64 rng(20261223);
    int took=0,off=0;
    std::size_t coefficients=0;
    auto gen=[&](int which,std::int64_t initial){
        V x;
        const int top=1+rng()%53;
        for(int j=0;j<top;++j){
            const int amount=which==0?1+(top-j)/5:which==1?int(rng()%7):1+(top-j)/12+int(j==top/3)*6;
            for(int c=0;c<amount;++c)x.push_back(initial+j);
        }
        if(x.empty())x.push_back(initial);
        return x;
    };
    for(int t=0;t<7000;++t){
        auto a=gen(t%4==0?0:t%9==0?2:1,t%2?LLONG_MIN:LLONG_MAX-166);
        auto b=gen(t%3==0?0:t%7==0?2:1,t%5?LLONG_MAX-166:LLONG_MIN);
        const auto fa=shape(vd::inverse_curve(a,int(I(a.back())-a.front()))).drops;
        const auto fb=shape(vd::inverse_curve(b,int(I(b.back())-b.front()))).drops;
        assert(std::min(fa,5)==vd::inverse_drops(a)&&std::min(fb,5)==vd::inverse_drops(b));
        const auto expected=brute(a,b),got=value_dual(a,b);
        if(got.empty())++off;
        else {
            assert(got==expected);
            ++took;coefficients+=got.size();
        }
        if(t<1000)assert(bounded_monotone_min_plus(a,b)==expected);
    }
    auto a=gen(0,LLONG_MIN),b=gen(1,LLONG_MAX-166);
    assert(value_dual(a,b,0).empty());
    assert(value_dual({},b).empty());
    const V both_high(1301,LLONG_MAX), both_low(1511,LLONG_MIN);
    assert(value_dual(both_high,both_high,0)==Values(2601,I(LLONG_MAX)*2));
    assert(value_dual(both_low,both_low,0)==Values(3021,I(LLONG_MIN)*2));
    const V huge{LLONG_MIN,LLONG_MAX}, gap{LLONG_MIN,LLONG_MIN+1,LLONG_MIN+2,LLONG_MIN+6};
    assert(value_dual(huge,gap).empty());
    assert(bounded_monotone_min_plus(huge,gap)==brute(huge,gap));
    assert(value_dual(gap,gap,12)==brute(gap,gap));
    assert(value_dual(gap,gap,11).empty());
    assert(took>4000 && off>1000);
    std::cout<<took<<" eligible exact, "<<coefficients<<" coefficients, "<<off<<" refusals\n";
}
