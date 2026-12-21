#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/EisensteinEuclid.hpp
// https://28q.github.io/eezCPLibrary/daily/math/EisensteinEuclid.hpp.html
#include <stdexcept>
#include <utility>

namespace eez::daily {
// omega satisfies omega^2 + omega + 1 = 0. Z must hold all exact intermediates.
template<class Z>
struct EisensteinInteger {
    Z a{},b{};
    friend bool operator==(const EisensteinInteger&,const EisensteinInteger&)=default;
    friend EisensteinInteger operator+(const EisensteinInteger& x,const EisensteinInteger& y) {
        return {x.a+y.a,x.b+y.b};
    }
    friend EisensteinInteger operator-(const EisensteinInteger& x,const EisensteinInteger& y) {
        return {x.a-y.a,x.b-y.b};
    }
    friend EisensteinInteger operator*(const EisensteinInteger& x,const EisensteinInteger& y) {
        return {x.a*y.a-x.b*y.b,x.a*y.b+x.b*y.a-x.b*y.b};
    }
    EisensteinInteger conjugate() const { return {a-b,-b}; }
    Z norm() const { return a*a-a*b+b*b; }
};

template<class Z>
std::pair<EisensteinInteger<Z>,EisensteinInteger<Z>> eisenstein_divmod(
    const EisensteinInteger<Z>& x,const EisensteinInteger<Z>& y) {
    using E=EisensteinInteger<Z>;
    const Z den=y.norm();
    if(den==Z{0}) throw std::domain_error("Eisenstein division by zero");
    const auto xy=x*y.conjugate();
    const auto floor=[&](const Z& u) {
        Z q=u/den;
        if(u%den<Z{0}) q=q-Z{1};
        return q;
    };
    const auto a=floor(xy.a),b=floor(xy.b);
    E q{a,b},r=x-q*y;
    Z best=r.norm();
    for(int i=0;i<=1;++i) for(int j=0;j<=1;++j) if(i||j) {
        const E s{a+Z{i},b+Z{j}};
        const auto t=x-s*y;
        const Z norm=t.norm();
        if(norm<best) { q=s;r=t;best=norm; }
    }
    return {q,r};
}

template<class Z>
struct EisensteinBezout { EisensteinInteger<Z> gcd,u,v; };

template<class Z>
EisensteinBezout<Z> eisenstein_extended_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {
    using E=EisensteinInteger<Z>;
    const E zero{},one{Z{1},Z{0}},unit{Z{1},Z{1}};
    E u=one,v=zero,s=zero,t=one;
    while(y!=zero) {
        auto [q,r]=eisenstein_divmod(x,y);
        if(r==zero) { x=y;u=s;v=t;break; }
        x=y;y=r;
        const auto next_u=u-q*s,next_v=v-q*t;
        u=s;s=next_u;v=t;t=next_v;
    }
    E factor=one,best=x,rot=one;
    for(int i=1;i<6;++i) {
        rot=rot*unit;
        const E candidate=rot*x;
        if(candidate.a>best.a || (candidate.a==best.a && candidate.b>best.b)) {
            factor=rot;best=candidate;
        }
    }
    return {best,u*factor,v*factor};
}

template<class Z>
EisensteinInteger<Z> eisenstein_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {
    return eisenstein_extended_gcd(x,y).gcd;
}
}  // namespace eez::daily
