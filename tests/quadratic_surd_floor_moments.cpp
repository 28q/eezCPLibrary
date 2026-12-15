#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <boost/multiprecision/cpp_int.hpp>
#include "../daily/math/QuadraticSurdFloorMoments.hpp"

using Z=boost::multiprecision::cpp_int;
using Plan=eez::daily::QuadraticSurdFloorMoments<Z>;
using X=Plan::Surd;
using U=std::uint64_t;

// Compare against k by signs and a single exact square comparison.
bool ge(const X& x,const Z& d,const Z& k) {
    const Z a=x.a-k*x.c, b=x.b;
    if (d==0 || b==0) return a>=0;
    if (a>=0 && b>0) return true;
    if (a<0 && b<0) return false;
    if (b>0) return b*b*d>=a*a;
    return a*a>=b*b*d;
}

Z floor_scan(const X& x,const Z& d) {
    Z l=-1,r=1;
    while (!ge(x,d,l)) l*=2;
    while (ge(x,d,r)) r*=2;
    while (r-l>1) {
        const Z m=l+(r-l)/2;
        if (ge(x,d,m)) l=m;
        else r=m;
    }
    return l;
}

X at(const X& a,const X& b,U i) {
    return {a.a*b.c*i+b.a*a.c,a.b*b.c*i+b.b*a.c,a.c*b.c};
}

void trial(const Plan& plan,const Z& d,const X& a,const X& b,U n) {
    Z s=0,g=0,c=0,q=0;
    for (U i=0;i<n;++i) {
        const X x=at(a,b,i);
        const Z y=floor_scan(x,d);
        assert(plan.floor(x)==y);
        s+=y; g+=i*y; c+=y*(y-1)/2; q+=y*y;
    }
    const auto r=plan.moments(n,a,b);
    assert(r.sum==s && r.index_weighted==g && r.binomial==c && r.squares==q);
}

int main() {
    std::mt19937_64 rng(6643);
    U scanned=0;
    for (int d=0;d<=120;++d) {
        const Plan plan(d);
        for(int rep=0;rep<80;++rep) {
            const auto gen=[&](){return X{int(rng()%25)-12,int(rng()%25)-12,1+rng()%20};};
            const U n=rng()%25;
            trial(plan,d,gen(),gen(),n);
            scanned+=n;
        }
    }
    for (int r=0;r<240;++r) {
        const Z x=(Z(1)<<172)+rng(), d=x*x+(r%3-1);
        const Z c=(Z(1)<<192)+rng();
        const Plan plan(d);
        const U n=5+rng()%12;
        trial(plan,d,{-x,1,c},{3*x,-3,c},n);
        trial(plan,d,{x,-1,3},{-x,1,5},n);
        scanned+=2*n;
    }

    const U n=std::numeric_limits<U>::max();
    const Z half=n/2, c=Z(1)<<140;
    // alpha is just above 1/2; beta lies between -1/2 and 0.
    // y[2j]=j-1 and y[2j+1]=j at every U64 index.
    const Plan sqrt2(2);
    const auto r=sqrt2.moments(n,{c,2,2*c},{0,-1,8});
    const Z j1=half*(half-1)/2, j2=half*(half-1)*(2*half-1)/6;
    const Z tail=half-1, s=2*j1-half+tail;
    const Z weighted=4*j2-j1+2*half*tail, sq=2*j2-2*j1+half+tail*tail;
    assert(r.sum==s && r.index_weighted==weighted && r.squares==sq);
    assert(r.binomial==(sq-s)/2);
    const auto zero=sqrt2.moments(0,{0,1,1},{1,-1,1});
    assert(zero.sum==0 && zero.index_weighted==0 && zero.binomial==0 && zero.squares==0);
    for (const Z& denom:std::array<Z,2>{0,-1}) {
        try { (void)sqrt2.floor({3,2,denom}); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    try { (void)Plan(-1); assert(false); }
    catch (const std::invalid_argument&) {}
    std::cout<<scanned<<" exact square-comparison floor checks\n";
}
