#include "../daily/math/BoundedRationalNeighbors.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>

using U=std::uint64_t;
using Wide=__uint128_t;
using Frac=eez::daily::RationalFraction;
using eez::daily::bounded_rational_neighbors;
static bool less(Frac a,Frac b) {
    return Wide(a.numerator)*b.denominator<Wide(b.numerator)*a.denominator;
}
static void brute(U x,U y,U P,U Q) {
    auto got=bounded_rational_neighbors(x,y,P,Q);
    Frac lo{0,1},hi{1,0},target{x,y};
    for(U p=1;p<=P;++p) for(U q=1;q<=Q;++q) if(std::gcd(p,q)==1) {
        Frac a{p,q};
        if(!less(target,a) && less(lo,a)) lo=a;
        if(!less(a,target) && less(a,hi)) hi=a;
    }
    assert(got.lower==lo && got.upper==hi);
}
static void certify(U x,U y,U P,U Q) {
    auto [lo,hi]=bounded_rational_neighbors(x,y,P,Q);
    Frac target{x,y};
    auto valid=[&](Frac f) {
        return f.numerator<=P && f.denominator<=Q &&
               std::gcd(f.numerator,f.denominator)==1;
    };
    assert(valid(lo) && valid(hi));
    if(lo==hi) {
        assert(lo.numerator && lo.denominator);
        assert(!less(target,lo) && !less(lo,target));
    } else {
        assert(lo.denominator && hi.numerator);
        assert(less(lo,target) && less(target,hi));
        assert(Wide(lo.denominator)*hi.numerator-Wide(lo.numerator)*hi.denominator==1);
        assert(Wide(lo.numerator)+hi.numerator>P || Wide(lo.denominator)+hi.denominator>Q);
    }
}
int main() {
    for(U x=1;x<=22;++x) for(U y=1;y<=22;++y)
        for(U P=1;P<=10;++P) for(U Q=1;Q<=10;++Q) brute(x,y,P,Q);
    constexpr U max=std::numeric_limits<U>::max();
    for(U x:{U(1),U(2),max-1,max}) for(U y:{U(1),U(2),max-1,max})
        for(U P:{U(1),max-1,max}) for(U Q:{U(1),max-1,max}) certify(x,y,P,Q);
    U a=1,b=1;
    while(max-a>=b) {
        U c=a+b;
        certify(c,b,c-1,b);
        certify(b,c,b,c-1);
        a=b;b=c;
    }
    std::mt19937_64 rng(54018);
    auto not_zero=[&]{return std::max<U>(1,rng());};
    for(int i=0;i<40000;++i) {
        U x=not_zero(),y=not_zero(),p=not_zero(),q=not_zero();
        if(i%5==0) p=p%20+1;
        if(i%5==1) q=q%20+1;
        certify(x,y,p,q);
        if(i%7==0) {
            U g=std::gcd(x,y);
            auto z=bounded_rational_neighbors(x,y,x/g,y/g);
            assert(z.lower==z.upper);
        }
    }
    for(auto [x,y,p,q] : {std::tuple<U,U,U,U>{0,1,1,1},{1,0,1,1},{1,1,0,1},{1,1,1,0}}) {
        bool rejected=false;
        try { bounded_rational_neighbors(x,y,p,q); }
        catch(const std::invalid_argument&) {rejected=true;}
        assert(rejected);
    }
}
