#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DifferentialSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/DifferentialSeries.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// y' = a y + b. The integrating factor is 1/E where E=exp(integral a).
inline Series linear_ode(const Series& a,const Series& b,mint y0,usize n) {
    if (!n) return {};
    auto e=a.pre(n-1).integral().exp(n);
    auto h=b.div(e,n-1).integral();
    h[0]=y0;
    return e.mul(h,n);
}

// eval(y,m) returns F(x,y) and its partial derivative w.r.t. y, mod x^m.
// Replacing F(x,z) by F(x,y)+(z-y)F_y(x,y) doubles the known precision.
template<class Eval>
Series solve_ode(Eval eval,mint y0,usize n) {
    if (!n) return {};
    Series y{y0};
    while (y.size()<n) {
        usize m=std::min(n-y.size(),y.size())+y.size()-1;
        auto [f,fy]=eval(y.pre(m),m);
        y=linear_ode(fy,f.pre(m)-fy.mul(y,m),y0,m+1);
    }
    return y;
}

// F = a + b*y + c*y^2, including y' = 1 + y^2 for the tangent.
inline Series riccati(const Series& a,const Series& b,const Series& c,mint y0,usize n) {
    return solve_ode([&](const Series& y,usize m) {
        auto cy=c.mul(y,m);
        auto f=a.pre(m)+(b.pre(m)+cy).mul(y,m);
        return std::pair{std::move(f),b.pre(m)+cy*2};
    },y0,n);
}

inline std::pair<Series,Series> sincos(const Series& f,usize n) {
    const auto i=mint(3).pow((ntt998::mod-1)/4);
    auto e=(f.pre(n)*i).exp(n),r=e.inv(n);
    const auto half=mint(2).inv();
    return {(r-e)*(i*half),(e+r)*half};
}
inline Series tangent(const Series& f,usize n) {
    auto [s,c]=sincos(f,n);
    return s.div(c,n);
}
inline Series arctangent(const Series& f,usize n) {
    if (!n) return {};
    if (f.coeff(0)!=0) throw std::invalid_argument("atan constant");
    return f.pre(n).diff().div(Series{1}+f.mul(f,n-1),n-1).integral();
}
inline Series arcsine(const Series& f,usize n) {
    if (!n) return {};
    if (f.coeff(0)!=0) throw std::invalid_argument("asin constant");
    if (n==1) return {0};
    auto root=(Series{1}-f.mul(f,n-1)).sqrt(n-1).value();
    if (root[0]!=1) root=-root;
    return f.pre(n).diff().div(root,n-1).integral();
}
} // namespace eez::daily::fps998
