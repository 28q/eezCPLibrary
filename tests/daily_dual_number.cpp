#include "../daily/math/DualNumber.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using R=long double;

static bool close(R a,R b) {
    return std::abs(a-b)<3e-13L*std::max({1.L,std::abs(a),std::abs(b)});
}

int main() {
    std::mt19937 rng(484574);
    using D=DualNumber<R,3>;
    for (int j=0;j<5000;++j) {
        const R x=(int(rng()%2001)-1000)/1300.L;
        const R y=(1+rng()%1300)/1000.L;
        const R z=(1+rng()%1300)/1000.L;
        const D a=D::variable(x,0),b=D::variable(y,1),c=D::variable(z,2);
        const auto v=integer_power(a,3)*b+sin(a*c)+exp(a*b)+b/c+sqrt(c)+log1p(b);
        const R ex=std::exp(x*y),co=std::cos(x*z),rt=std::sqrt(z);
        const R expected=x*x*x*y+std::sin(x*z)+ex+y/z+rt+std::log1p(y);
        assert(close(v.value(),expected));
        assert(close(v.gradient()[0],3*x*x*y+z*co+y*ex));
        assert(close(v.gradient()[1],x*x*x+x*ex+1/z+1/(1+y)));
        assert(close(v.gradient()[2],x*co-y/(z*z)+1/(2*rt)));
        const auto u=cos(a)-tan(a)+expm1(b)+log(b)+integer_power(c,-3);
        const R t=std::tan(x);
        assert(close(u.value(),std::cos(x)-t+std::expm1(y)+std::log(y)+1/(z*z*z)));
        assert(close(u.gradient()[0],-std::sin(x)-1-t*t));
        assert(close(u.gradient()[1],std::exp(y)+1/y));
        assert(close(u.gradient()[2],-3/(z*z*z*z)));
    }
    using F=ModInt<998244353>;
    using A=DualNumber<F,2>;
    for (int j=0;j<4000;++j) {
        const F x(rng()),y(1+rng()%1000000);
        auto a=A::variable(x,0);
        const auto b=A::variable(y,1);
        auto power=integer_power(a,7);
        a+=b;
        a*=a;
        power/=b;
        const auto q=power+a;
        assert(q.value()==x.pow(7)/y+(x+y)*(x+y));
        assert(q.gradient()[0]==F(7)*x.pow(6)/y+F(2)*(x+y));
        assert(q.gradient()[1]==F(0)-x.pow(7)/(y*y)+F(2)*(x+y));
    }
    const D one=D::variable(1,1);
    const auto min=std::numeric_limits<std::int64_t>::min();
    assert(integer_power(one,min).gradient()[1]==static_cast<R>(min));
    const auto maximum=std::numeric_limits<std::uint64_t>::max();
    assert(integer_power(one,maximum).gradient()[1]==static_cast<R>(maximum));
    const auto zero=integer_power(D::variable(0,0),0);
    assert(zero.value()==1&&zero.gradient()==D::Gradient{});
    const D parameter(2,{3,4,5});
    assert((R{4}*parameter-1).value()==7&&(R{4}*parameter-1).gradient()[1]==16);
    try { (void)D::variable(1,3);assert(false); }
    catch (const std::out_of_range&) {}
}
