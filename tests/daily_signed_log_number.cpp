#include "../daily/math/SignedLogNumber.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using L=SignedLogNumber;
using R=long double;
using V=std::vector<L>;

static bool within(R a,R b,R scale,R tol=4e-13L) {
    return std::abs(a-b)<=tol*scale;
}

int main() {
    std::mt19937 rng(92370);
    for (int j=0;j<21000;++j) {
        auto draw=[&] {
            const R coefficient=(int(rng()%200001)-100000)/10001.L;
            return std::ldexp(coefficient,int(rng()%221)-110);
        };
        const R a=draw(),b=draw();
        const L x(a),y(b);
        const R scale=std::max(std::abs(a),std::abs(b));
        assert(within((x+y).value(),a+b,scale));
        assert(within((x-y).value(),a-b,scale));
        assert(within((x*y).value(),a*b,std::abs(a*b)));
        if (b) assert(within((x/y).value(),a/b,std::abs(a/b)));
        assert((x<y)==(a<b)&&(x>y)==(a>b)&&(-x).sign()==-x.sign());
        const std::int64_t e=int(rng()%9)-4;
        if (a||e>=0) {
            const R v=std::pow(a,e);
            assert(within(x.power(e).value(),v,std::abs(v)));
        }
    }
    for (int j=0;j<3000;++j) {
        V w(1+rng()%50);
        std::vector<R> direct(w.size());
        R total=0;
        for (std::size_t i=0;i<w.size();++i) {
            direct[i]=(1+rng()%777)/17.L;
            w[i]=L(direct[i]);total+=direct[i];
        }
        const auto got=normalize_log_weights(w);
        for (std::size_t i=0;i<w.size();++i) assert(within(got[i],direct[i]/total,1));
    }
    const auto tiny=L::from_log(-1,-20000),huge=L::from_log(1,20000);
    assert(tiny.sign()==-1&&tiny.value()==0&&std::isinf(huge.value()));
    assert(tiny*huge==L(-1)&&huge/huge==L(1));
    assert((huge+(-huge))==L{}&&(-tiny).sign()==1&&tiny<L{});
    const auto almost=L::from_log(1,1e-18L)-L(1);
    assert(almost.sign()==1&&within(almost.value(),std::expm1(1e-18L),1e-18L));
    const auto max=std::numeric_limits<R>::max();
    const auto big=L::from_log(1,max);
    const auto normalized=normalize_log_weights(V{big,big,L{},L::from_log(1,-max)});
    assert(normalized[0]==0.5L&&normalized[1]==0.5L&&normalized[2]==0&&normalized[3]==0);
    assert(L{}.power(0)==L(1)&&L::from_log(1,-std::numeric_limits<R>::infinity())==L{});
    try { (void)(L{1}/L{});assert(false); }
    catch (const std::domain_error&) {}
    try { (void)(big*big);assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)normalize_log_weights(V{L(-2),L(1)});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)normalize_log_weights(V{L{},L{}});assert(false); }
    catch (const std::domain_error&) {}
}
