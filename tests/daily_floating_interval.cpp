#include "../daily/math/FloatingInterval.hpp"
#include <bit>
#include <cassert>
#include <cstdint>
#include <random>
#include <utility>

using F=eez::daily::FloatingInterval<float>;
using D=eez::daily::FloatingInterval<double>;
using L=long double;

template<class Interval>
static bool encloses(Interval x,L y) {
    return static_cast<L>(x.lower())<=y&&y<=static_cast<L>(x.upper());
}

int main() {
    std::mt19937 rng(20260958);
    auto draw=[&]{
        for (;;) {
            const auto x=std::bit_cast<float>(static_cast<std::uint32_t>(rng()));
            if (std::isfinite(x)) return x;
        }
    };
    for (int z=0;z<18000;++z) {
        float a=draw(),b=draw(),c=draw(),d=draw();
        if (a>b) std::swap(a,b);
        if (c>d) std::swap(c,d);
        const F x(a,b),y(c,d);
        const auto sum=x+y,difference=x-y,product=x*y,neg=-x,square=x.square();
        const L samples_x[]{a,(static_cast<L>(a)+b)/2,b};
        const L samples_y[]{c,(static_cast<L>(c)+d)/2,d};
        for (const L u:samples_x) {
            assert(encloses(neg,-u)&&encloses(square,u*u));
            for (const L v:samples_y)
                assert(encloses(sum,u+v)&&encloses(difference,u-v)&&encloses(product,u*v));
        }
        if (c>0||d<0) {
            const auto q=x/y;
            for (const L u:samples_x)
                for (const L v:samples_y) assert(encloses(q,u/v));
        }
        if (a>=0) {
            const auto root=x.square_root();
            for (const L u:samples_x) assert(encloses(root,std::sqrt(u)));
        }
        const auto united=hull(x,y);
        assert(united.lower()==std::min(a,c)&&united.upper()==std::max(b,d));
        const auto common=intersection(x,y);
        assert(bool(common)==(std::max(a,c)<=std::min(b,d)));
        if (common) assert(common->lower()==std::max(a,c)&&common->upper()==std::min(b,d));
    }
    const auto inf=std::numeric_limits<double>::infinity(),max=std::numeric_limits<double>::max();
    const auto tiny=std::numeric_limits<double>::denorm_min();
    const auto over=D(max)*D(2);
    assert(over.lower()==max&&over.upper()==inf);
    const auto under=D(tiny)*D(0.25);
    assert(under.lower()==0&&under.upper()==tiny);
    const auto entire=D::entire();
    assert(entire.lower()==-inf&&entire.upper()==inf);
    const auto zero=entire*D(0);
    assert(zero.lower()==0&&zero.upper()==0);
    const auto positive=D(1,inf).reciprocal(),negative=D(-inf,-1).reciprocal();
    assert(positive.lower()==0&&positive.contains(1)&&!positive.contains(-1));
    assert(negative.upper()==0&&negative.contains(-1)&&!negative.contains(1));
    assert((D(1e16)+D(1)-D(1e16)).contains(1));
    assert(D(-1,2).square().lower()==0);
    assert(D(0,inf).square_root().upper()==inf);
    try { (void)(D(1)/D(-1,2));assert(false); }
    catch (const std::domain_error&) {}
    try { (void)D(-1,2).square_root();assert(false); }
    catch (const std::domain_error&) {}
    try { (void)D(inf);assert(false); }
    catch (const std::invalid_argument&) {}
}
