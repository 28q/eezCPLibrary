#include "../daily/math/PythagoreanTriples.hpp"
#include <array>
#include <cassert>
#include <limits>
#include <numeric>
#include <set>

using namespace eez::daily;
using U=std::uint64_t;
using Key=std::array<U,3>;
using Keys=std::set<Key>;

static Keys enumerated(U limit,PythagoreanBound bound,PythagoreanMode mode) {
    Keys out;
    const auto complete=for_each_pythagorean_triple(limit,bound,mode,[&](PythagoreanTriple p){
        assert(p.a<=p.b&&p.a*p.a+p.b*p.b==p.c*p.c);
        assert(out.insert({p.a,p.b,p.c}).second);
        return true;
    });
    assert(complete);
    return out;
}

int main() {
    using B=PythagoreanBound;
    using M=PythagoreanMode;
    for (const U limit:{0,1,4,5,11,12,13,25,97,641})
        for (const auto bound:{B::hypotenuse,B::perimeter})
            for (const auto mode:{M::primitive,M::all}) {
                Keys brute;
                for (U c=1;c<=limit;++c) {
                    U b=c-1;
                    for (U a=1;a<=b;++a) {
                        while (a*a+b*b>c*c) --b;
                        if (a<=b&&a*a+b*b==c*c&&
                            (bound==B::hypotenuse||a+b+c<=limit)&&
                            (mode==M::all||std::gcd(a,b)==1))
                            brute.insert({a,b,c});
                    }
                }
                assert(enumerated(limit,bound,mode)==brute);
            }
    // Euclid's coprime-pair parametrization is independent of the tree traversal.
    for (const U limit:{1000,10000,100000})
        for (const auto bound:{B::hypotenuse,B::perimeter})
            for (const auto mode:{M::primitive,M::all}) {
                Keys other;
                for (U m=2;m*m<=limit;++m) for (U n=1;n<m;++n) {
                    if ((m+n)%2==0||std::gcd(m,n)!=1) continue;
                    const U a=m*m-n*n,b=2*m*n,c=m*m+n*n;
                    const U w=bound==B::hypotenuse?c:a+b+c;
                    for (U k=1;k*w<=limit;++k) {
                        other.insert({k*std::min(a,b),k*std::max(a,b),k*c});
                        if (mode==M::primitive) break;
                    }
                }
                assert(enumerated(limit,bound,mode)==other);
            }
    const auto max=std::numeric_limits<U>::max();
    U count=0;
    const auto complete=for_each_pythagorean_triple(max,B::perimeter,M::primitive,[&](PythagoreanTriple){
        return ++count<73000;
    });
    assert(!complete&&count==73000);
    const auto full=for_each_pythagorean_triple(max,B::hypotenuse,M::all,[&](PythagoreanTriple p){
        assert(p.a==3&&p.b==4&&p.c==5);
        return false;
    });
    assert(!full);
    // A very large primitive parent from Euclid: m and n have opposite parity.
    constexpr U m=U{1}<<31,n=m-1;
    const PythagoreanTriple large{m*m-n*n,2*m*n,m*m+n*n};
    const auto a=pythagorean_detail::child(large,0,max);
    assert(a&&a->c>large.c);
    assert(!pythagorean_detail::child(large,1,max));
    assert(!pythagorean_detail::child(large,2,max));
    assert(!pythagorean_detail::weight(large,B::perimeter,large.c));
}
