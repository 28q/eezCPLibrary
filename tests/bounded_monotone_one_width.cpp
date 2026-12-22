#include "fast/convolution/detail/BoundedMonotoneOneWidth.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace D=eez::fast::bounded_monotone_min_plus_detail::one_width;
using W=std::uint64_t;
using Y=__uint128_t;

template<class T>
std::vector<T> naive(const std::vector<T>& a,const std::vector<T>& b){
    if(a.empty()||b.empty())return {};
    std::vector<T> out(a.size()+b.size()-1,~T(0));
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)
        out[i+j]=std::min(out[i+j],T(a[i]+b[j]));
    return out;
}

int main(){
    std::mt19937_64 rng(5069277);
    W compared=0,packed=0,direct=0;
    for(int s=0;s<4450;++s){
        const int n=1+int(rng()%110),m=1+int(rng()%110),w=s%33;
        std::vector<W> a(n),b(m);
        const auto horizon=rng()%21;
        for(W& v:a)v=63+rng()%unsigned(w+1);
        for(W& v:b)v=s%5==0?std::numeric_limits<W>::max()-500-rng()%4558:
                          (s%5==1?rng()%12:rng()%3517);
        if(s%5==2)for(int j=0;j<m;++j)b[j]+=W(j)*(horizon/3);
        if(s%5==3)for(int j=0;j<m;++j)b[j]+=W(m-1-j)*horizon;
        if(s%5==4)for(int j=0;j<m;++j)b[j]+=W(j%31)*horizon;
        if(s&1)std::swap(a,b);
        const auto want=naive(a,b);
        for(auto mode:{D::Strategy::adaptive,D::Strategy::direct,D::Strategy::packed}){
            D::Work work;
            assert(D::product(a,b,&work,mode)==want);
            packed+=unsigned(work.packed_stripes);
            direct+=unsigned(work.direct_stripes);
            compared+=want.size();
        }
    }
    for(int s=0;s<650;++s){
        const int n=17+int(rng()%103),m=11+int(rng()%165);
        std::vector<Y> a(n),b(m);
        const Y base=(Y(1)<<94)+rng(),step=Y(1)<<73;
        for(Y& v:a)v=base+rng()%42;
        for(int j=0;j<m;++j){
            b[j]=(s%2?j:m-j)*step+rng()%341;
            if(s%5==0&&j%11==0)b[j]+=Y(1)<<111;
        }
        const auto want=naive(a,b);
        for(auto mode:{D::Strategy::adaptive,D::Strategy::packed}){
            D::Work work;
            assert(D::product(b,a,&work,mode)==want);
            compared+=want.size();
        }
    }
    {
        const std::vector<W> a{11,13,12,11,12,15,14},b{10,1,9,2,8,3,7,4,6,5};
        assert(D::product(a,b,nullptr,D::Strategy::direct,96,0).empty());
        assert(D::product(a,b,nullptr,D::Strategy::packed,96,0,0).empty());
        assert(D::product(a,b,nullptr,D::Strategy::direct,0).empty());
        assert(D::product(std::vector<W>{},a).empty());
    }
    assert(packed>0&&direct>0);
    std::cout<<compared<<" exact coefficients in direct/packed/adaptive and wide residual checks, "
             <<packed<<" packed + "<<direct<<" direct stripes\n";
}
