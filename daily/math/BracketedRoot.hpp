#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BracketedRoot.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BracketedRoot.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <optional>
#include <stdexcept>

namespace eez::daily {

struct BracketedRoot {
    long double left,right,best,f_best;
    std::size_t evaluations;
    bool converged;
};

// Bisection guarantees interval contraction; a Ridder step may refine it further.
template<class Function>
std::optional<BracketedRoot> bracketed_root(Function&& f,long double left,long double right,
    long double abs_tol=0,long double rel_tol=1e-12L,std::size_t max_iterations=128) {
    if (!std::isfinite(left)||!std::isfinite(right)||left>right||
        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))
        throw std::invalid_argument("invalid root bracket or tolerance");
    std::size_t evaluations=0;
    auto eval=[&](long double x) -> long double {
        const long double y=f(x);
        if (!std::isfinite(y)) throw std::domain_error("nonfinite root function value");
        ++evaluations;
        return y;
    };
    auto a=left,b=right,fa=eval(a);
    const auto exact=[&](long double x) {
        return BracketedRoot{x,x,x,0,evaluations,true};
    };
    if (fa==0) return exact(a);
    if (a==b) return std::nullopt;
    auto fb=eval(b);
    if (fb==0) return exact(b);
    if (std::signbit(fa)==std::signbit(fb)) return std::nullopt;
    const auto finish=[&](bool converged) {
        const bool choose_left=std::abs(fa)<=std::abs(fb);
        return BracketedRoot{a,b,choose_left?a:b,choose_left?fa:fb,evaluations,converged};
    };
    const auto update=[&](long double x,long double fx){
        if (std::signbit(fx)==std::signbit(fa)) { a=x;fa=fx; }
        else { b=x;fb=fx; }
    };
    const auto done=[&](long double m) {
        if (m==a||m==b) return true;
        const auto scale=std::max(std::abs(a),std::abs(b));
        return std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;
    };
    for (std::size_t k=0;k<max_iterations;++k) {
        const auto m=std::midpoint(a,b);
        if (done(m)) return finish(true);
        const auto fm=eval(m);
        if (fm==0) return exact(m);
        const auto old_a=a,old_b=b,old_fa=fa,old_fb=fb;
        update(m,fm);
        const auto scale=std::max({std::abs(old_fa),std::abs(old_fb),std::abs(fm)});
        const auto x=old_fa/scale,y=old_fb/scale,z=fm/scale;
        const auto d=std::sqrt(z*z-x*y);
        if (!(d>0)) continue;
        const auto fraction=std::abs(z/d);
        const auto toward_right=std::signbit(old_fa)==std::signbit(fm);
        const auto r=std::lerp(m,toward_right?old_b:old_a,fraction);
        if (!(a<r&&r<b)) continue;
        const auto fr=eval(r);
        if (fr==0) return exact(r);
        update(r,fr);
    }
    return finish(done(std::midpoint(a,b)));
}

} // namespace eez::daily
