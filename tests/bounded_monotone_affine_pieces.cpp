#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces;
using V=std::vector<std::int64_t>;
std::vector<I> brute(Span a,Span b) {
    std::vector<I> c(a.size()+b.size()-1,inf);
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)
        c[i+j]=std::min(c[i+j],I(a[i])+b[j]);
    return c;
}
int main(){
    std::mt19937_64 rng(20261223);
    std::uint64_t coeff=0,adopt=0,off=0;
    for(int t=0;t<10500;++t){
        const int n=1+rng()%283,m=1+rng()%302;
        const auto gen=[&](int len,std::int64_t start){
            V v(len,start);
            for(int i=1;i<len;){
                const int chunk=1+rng()%(t%9==0?5:63);
                const int d=rng()%901;
                for(int j=0;j<chunk && i<len;++i,++j)v[i]=v[i-1]+d;
            }
            return v;
        };
        auto a=gen(n,t%2?LLONG_MIN:LLONG_MAX-300000);
        auto b=gen(m,t%5?LLONG_MAX-300000:LLONG_MIN);
        auto z=product(a,b,t%12?60000:6,1,t%4==0);
        if(z.empty()){++off;continue;}
        assert(z==brute(a,b));
        ++adopt;coeff+=z.size();
    }
    const V A{LLONG_MIN,LLONG_MAX},B{LLONG_MIN,0,LLONG_MAX};
    assert(product(A,B,60000,1,false)==brute(A,B));
    assert(adopt>7500 && off>200);
    std::cout<<adopt<<" accepted "<<coeff<<" full coefficients and "<<off<<" declined\n";
}
