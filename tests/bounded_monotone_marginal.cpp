#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include "bounded_monotone_marginal_fixtures.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace D=eez::fast::bounded_monotone_min_plus_detail::marginal_band;
using namespace marginal_fixture;

std::vector<I> naive(const V& a,const V& b){
    std::vector<I> result(a.size()+b.size()-1,I(1)<<120);
    for(unsigned i=0;i<a.size();++i)for(unsigned j=0;j<b.size();++j)
        result[i+j]=std::min(result[i+j],I(a[i])+b[j]);
    return result;
}

int main(){
    std::mt19937_64 rng(229631882155);
    U queries=0,coefficients=0,rejections=0;
    for(int rep=0;rep<6000;++rep){
        const int n=int(rng()%21)+1,m=int(rng()%19)+1;
        V a(n),b(m);
        for(auto* x:{&a,&b}){
            for(auto& v:*x)v=(rep%4==0)?static_cast<std::int64_t>(rng()):std::int64_t(rng()%127)-63;
            std::sort(x->begin(),x->end());
        }
        const auto want=naive(a,b);
        for(U t:{U(0),U(16),rng(),std::numeric_limits<U>::max()}){
            const auto got=D::oriented(a,b,t,std::numeric_limits<U>::max());
            assert(got==want);++queries;coefficients+=got.size();
            const auto limited=D::oriented(a,b,t,U(rng()%90));
            if(limited.empty())++rejections;
            else {assert(limited==want);++queries;coefficients+=limited.size();}
            assert(D::oriented(b,a,t,std::numeric_limits<U>::max())==want);
            ++queries;coefficients+=got.size();
            for(int stride:{2,3,4,7})if(std::min(n,m)>=stride){
                const auto whole=D::oriented_hop(a,b,t,stride,std::numeric_limits<U>::max());
                assert(whole==want);++queries;coefficients+=whole.size();
                const auto capped=D::oriented_hop(a,b,t,stride,U(rng()%450));
                if(capped.empty())++rejections;
                else{assert(capped==want);++queries;coefficients+=capped.size();}
            }
        }
    }
    const V minmax{std::numeric_limits<std::int64_t>::min(),std::numeric_limits<std::int64_t>::max()};
    assert(D::oriented(minmax,minmax,std::numeric_limits<U>::max(),0)==naive(minmax,minmax));
    for(int mode:{300,301,302,303,304,305,306,307,308,309,310,311,312,313}){
        const auto [a,b]=make(12003,1331,mode,20261222);
        const auto want=naive(a,b);
        assert(eez::fast::bounded_monotone_min_plus(a,b)==want);
        D::Work work;
        const auto got=D::product(a,b,&work);
        if(mode==304||mode==305||mode==310)assert(got.empty());
        else{
            assert(got==want);
            if(mode==302)assert(work.reversed);
            if(mode==308)assert(work.stride==2);
            if(mode==309)assert(work.stride==4);
            if(mode==311)assert(got.back()>std::numeric_limits<std::int64_t>::max());
            if(mode==312)assert(got.front()<std::numeric_limits<std::int64_t>::min());
            if(mode==300)assert(!work.cells);
            else if(mode==303||mode==306)assert(work.cells);
            ++queries;coefficients+=got.size();
        }
    }
    std::cout<<queries<<" exact products / "<<coefficients<<" coefficients / "<<rejections<<" cap refusals\n";
}
