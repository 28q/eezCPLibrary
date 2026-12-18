#include "../daily/math/Rational64.hpp"
#include "../daily/fps/PadeApproximant.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
using Q=Rational64;

int main() {
    static_assert(Q(2,-4)==Q(-1,2));
    static_assert(Q(13,6)+Q(-6,5)==Q(29,30));
    static_assert(Q(12,35)/Q(-4,7)==Q(-3,5));
    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const U max=std::numeric_limits<U>::max();
    assert(Q(lo)-Q(lo)==Q{});
    assert(Q(lo)/Q(lo)==Q(1));
    assert(Q(hi,max)+Q(-hi,max)==Q{});
    assert(Q(hi-1,max)*Q(hi,hi-1)==Q(hi,max));
    assert(Q(max,max)==Q(1));
    assert(Q(lo,lo)==Q(1));
    assert(Q(lo,max)<Q(-1,2)&&Q(1,max)<Q(1,hi));
    assert(Q(hi,2)+Q(hi,2)==Q(hi));
    assert(Q(lo,2)+Q(lo,2)==Q(lo));
    assert(Q(hi,2)-Q(lo+1,2)==Q(hi));
    assert(Q(1,max)*Q(0)==Q{});
    try { (void)-Q(lo);assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)(Q(hi)+Q(1));assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)(Q(1,max)*Q(1,2));assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)(Q(1)/Q(0));assert(false); }
    catch (const std::domain_error&) {}
    try { (void)Q(1,0);assert(false); }
    catch (const std::invalid_argument&) {}

    // Integration: generic exact-field Padé succeeds over the rationals, not just prime fields.
    const std::vector<Q> f{Q(1),Q(2,3),Q(4,9)};
    const auto p=pade_approximant<Q>(f,0,1);
    assert(p&&p->numerator==std::vector<Q>{1}&&(p->denominator==std::vector<Q>{1,Q(-2,3)}));

    std::mt19937 rng(699187);
    for (int i=0;i<28000;++i) {
        const I a=I(rng()%100001)-50000,b=I(rng()%100001)-50000;
        const U c=1+rng()%50000,d=1+rng()%50000;
        const Q x(a,c),y(b,d);
        const I p1=a*static_cast<I>(d),p2=b*static_cast<I>(c);
        assert(x+y==Q(p1+p2,c*d));
        assert(x-y==Q(p1-p2,c*d));
        assert(x*y==Q(a*b,c*d));
        if (b) assert(x/y==Q(p1,p2));
        assert((x<=>y)==(p1<=>p2));
        auto z=x;
        z+=y;
        assert(z==x+y);
    }
}
