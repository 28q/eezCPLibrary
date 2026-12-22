#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace eez::fast::bounded_monotone_min_plus_detail::parity_band;
using V=std::vector<std::int64_t>;
std::vector<I> dense(Span a,Span b) {
    std::vector<I> c(a.size()+b.size()-1,I(1)<<110);
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)
        c[i+j]=std::min(c[i+j],I(a[i])+b[j]);
    return c;
}
int main(){
    std::uint64_t exact=0,tries=0;
    std::mt19937_64 rng(20261223);
    for(int t=0;t<3838;++t){
        const int n=2+rng()%122,m=2+rng()%156;
        V a(n,t%2?LLONG_MIN:LLONG_MAX-91250),b(m,t%3?LLONG_MAX-91250:LLONG_MIN);
        for(int i=1;i<n;++i)a[i]=a[i-1]+int(rng()%33)+((i&1)?34:1);
        for(int i=1;i<m;++i)b[i]=b[i-1]+int(rng()%33)+((i&1)?34:1);
        if(t%7==0)for(auto& x:a)x=LLONG_MIN;
        auto z=product(a,b,2);
        if(z.empty())continue;
        assert(z==dense(a,b));
        exact+=z.size();++tries;
    }
    assert(tries>1700 && exact>230000);
    for(int j=0;j<12;++j){
        const int n=1017+j,m=1112-j;
        V a(n,LLONG_MAX-1'000'000),b(m,LLONG_MAX-2'000'000);
        for(int i=1;i<n;++i)a[i]=a[i-1]+(i&1?163+int(rng()%11):int(rng()%10));
        for(int i=1;i<m;++i)b[i]=b[i-1]+(i&1?155+int(rng()%11):int(rng()%10));
        assert(product(a,b,16)==dense(a,b));
    }
    std::cout<<tries<<" parity calls "<<exact<<" exact coefficients\n";
}
