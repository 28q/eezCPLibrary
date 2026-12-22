#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include "bounded_monotone_sparse_curvature_fixtures.hpp"
#include <cassert>
#include <iostream>
#include <random>

namespace D=eez::fast::bounded_monotone_min_plus_detail::sparse_curvature;
using namespace curvature_fixture;

std::vector<I> naive(const V& a,const V& b){
    std::vector<I> z(a.size()+b.size()-1,I(1)<<120);
    for(unsigned i=0;i<a.size();++i)for(unsigned j=0;j<b.size();++j)
        z[i+j]=std::min(z[i+j],I(a[i])+b[j]);
    return z;
}

int main(){
    std::mt19937_64 rng(87165211);
    U count=0,coeff=0,declined=0;
    for(int u=0;u<6200;++u){
        V a(1+rng()%23),b(1+rng()%21);
        for(auto* v:{&a,&b}){
            for(auto& x:*v)x=u%6?
                std::int64_t(rng()%3881)-1940:std::int64_t(rng());
            std::sort(v->begin(),v->end());
        }
        const auto want=naive(a,b);
        for(I t:{I(0),I(rng()%7000)-3500,I(1)<<125,-(I(1)<<125)}){
            const auto z=D::with_threshold(a,b,t,std::numeric_limits<U>::max());
            assert(z==want);++count;coeff+=z.size();
            const auto c=D::with_threshold(a,b,t,U(rng()%250));
            if(c.empty())++declined;
            else{assert(c==want);++count;coeff+=c.size();}
        }
    }
    for(int mode:{240,241,242,243,244,245,246,247,248,249,250}){
        const auto [a,b]=make(8003,1111,mode,82409);
        const auto want=naive(a,b);
        assert(eez::fast::bounded_monotone_min_plus(a,b)==want);
        D::Work w;
        const auto z=D::product(a,b,&w);
        if(mode==243||mode==248||mode==250)assert(z.empty());
        else if(mode!=245||!z.empty()){
            assert(z==want);
            if(mode==244)assert(!w.cells);
            if(mode==246)assert(z.back()>std::numeric_limits<std::int64_t>::max());
            if(mode==247)assert(z.front()<std::numeric_limits<std::int64_t>::min());
            ++count;coeff+=z.size();
        }
    }
    std::cout<<count<<" exact products / "<<coeff<<" full coefficients / "<<declined<<" safe cap refusals\n";
}
