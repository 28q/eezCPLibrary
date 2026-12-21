#include "../daily/math/ModInt.hpp"
#include "../daily/math/QuadraticExtension.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {
using Matrix = std::array<int,4>;
template<int P> int mod(int x) { return (x%P + P)%P; }
template<int P> Matrix product(Matrix x, Matrix y) {
    Matrix z{};
    for (int i=0;i<2;i++) for (int j=0;j<2;j++) for (int k=0;k<2;k++)
        z[2*i+j] = mod<P>(z[2*i+j] + x[2*i+k]*y[2*k+j]);
    return z;
}
template<int P> Matrix power(Matrix x, std::uint64_t n) {
    Matrix z{1,0,0,1};
    while(n) { if(n&1) z=product<P>(z,x); n>>=1; x=product<P>(x,x); }
    return z;
}

template<int P, int D> void check() {
    using F=eez::daily::ModInt<P>;
    using Q=eez::daily::QuadraticExtension<F,D>;
    const Matrix I{1,0,0,1};
    // Multiplication acts on the coefficient column in the basis (1,u).
    auto matrix = [](Q x) -> Matrix {
        auto a=static_cast<int>(x.a.value()), b=static_cast<int>(x.b.value());
        return {a,mod<P>(D*b),b,a};
    };
    auto u=Q::generator();
    assert(u==Q(0,1) && u*u==Q(F(D)));
    assert(Q()==Q(0,0));
    for(int a=0;a<P;a++) for(int b=0;b<P;b++) {
        Q x(a,b);
        auto X=matrix(x);
        assert(x.conjugate()==Q(a,-b));
        assert(x.conjugate().conjugate()==x);
        assert(x.trace()==F(X[0]+X[3]));
        assert(x.norm()==F(X[0]*X[3]-X[1]*X[2]));
        assert(matrix(x.square()) == product<P>(X,X));
        auto xx=x; xx*=xx;
        assert(xx==x.square());
        auto inv=x.try_inverse();
        int witnesses=0;
        for(int c=0;c<P;c++) for(int d=0;d<P;d++) {
            Q y(c,d);
            auto M=product<P>(X,matrix(y));
            assert(matrix(x*y)==M);
            if(M==I) { assert(inv && *inv==y); ++witnesses; }
            assert(x+y==Q(a+c,b+d) && x-y==Q(a-c,b-d));
            auto t=x; t+=y; t-=y; assert(t==x);
            if(inv) {
                auto z=y; z/=x;
                assert(z*x==y && z==y/x);
            }
        }
        assert(witnesses==static_cast<int>(inv.has_value()));
        if (!inv) {
            auto t=Q(1);
            bool threw=false;
            try { t/=x; } catch(const std::domain_error&) { threw=true; }
            assert(threw && t==Q(1));
        }
        for (auto e: std::array<std::uint64_t,7>{0,1,2,3,43,101,std::numeric_limits<std::uint64_t>::max()})
            assert(matrix(x.pow(e))==power<P>(X,e));
    }
}
}
int main() {
    check<3,0>(); check<3,1>(); check<3,-1>();
    check<5,2>(); check<5,-1>(); check<5,-5>();
    check<7,3>(); check<7,1>(); check<7,0>();
    check<11,9>(); check<11,-2>();
    using F=eez::daily::ModInt<7>;
    using Q=eez::daily::QuadraticExtension<F,3>;
    static_assert(std::is_trivially_copyable_v<Q>);
    static_assert(Q(2,1).pow(3)==Q(26,15));
    using Large=eez::daily::QuadraticExtension<F,std::numeric_limits<std::int64_t>::min()>;
    assert(Large::generator().square()==Large(F(std::numeric_limits<std::int64_t>::min())));
}
