#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/GoldenSectionMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/GoldenSectionMinimum.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <stdexcept>

namespace eez::daily {

enum class GoldenMinimumStatus { tolerance, resolution, budget };

struct GoldenSectionMinimum {
    long double left,right,best,f_best;
    std::size_t evaluations;
    GoldenMinimumStatus status;
};

// Minimize a continuous function strictly monotone on each side of its (possibly flat) minimum.
template<class Function>
GoldenSectionMinimum golden_section_minimum(Function&& f,long double left,long double right,
        long double abs_tol=1e-12L,long double rel_tol=1e-12L,std::size_t max_steps=256) {
    using R=long double;
    if (!std::isfinite(left)||!std::isfinite(right)||left>right||
        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))
        throw std::invalid_argument("invalid minimization interval or tolerance");

    std::size_t calls=0;
    const auto eval=[&](R x) {
        const R y=f(x);
        if (!std::isfinite(y)) throw std::domain_error("nonfinite minimization value");
        ++calls;
        return y;
    };
    R a=left,b=right,fa=eval(a),fb=(a==b?fa:eval(b));
    R c=a,d=b,fc=fa,fd=fb;
    const auto done=[&]{
        const R scale=std::max(std::abs(a),std::abs(b));
        return a==b||std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;
    };
    const auto finish=[&](GoldenMinimumStatus stop) {
        R x=a,y=fa;
        const auto use=[&](R u,R v) {
            if (a<=u&&u<=b&&(v<y||(v==y&&u<x))) { x=u;y=v; }
        };
        use(b,fb);use(c,fc);use(d,fd);
        return GoldenSectionMinimum{a,b,x,y,calls,stop};
    };
    if (done()) return finish(GoldenMinimumStatus::tolerance);
    if (!max_steps) return finish(GoldenMinimumStatus::budget);
    constexpr R G=0.618033988749894848204586834365638L;
    c=std::lerp(a,b,1-G);
    d=std::lerp(a,b,G);
    if (!(a<c&&c<d&&d<b)) {
        c=a;d=b;
        const R m=std::midpoint(a,b);
        if (a<m&&m<b) { c=m;fc=eval(c); }
        return finish(GoldenMinimumStatus::resolution);
    }
    fc=eval(c);fd=eval(d);

    for (std::size_t step=0;step<max_steps;++step) {
        if (fc<=fd) {
            b=d;fb=fd;d=c;fd=fc;
            if (done()) return finish(GoldenMinimumStatus::tolerance);
            if (step+1==max_steps) break;
            const R next=std::lerp(a,b,1-G);
            if (!(a<next&&next<d)) return finish(GoldenMinimumStatus::resolution);
            c=next;fc=eval(c);
        } else {
            a=c;fa=fc;c=d;fc=fd;
            if (done()) return finish(GoldenMinimumStatus::tolerance);
            if (step+1==max_steps) break;
            const R next=std::lerp(a,b,G);
            if (!(c<next&&next<b)) return finish(GoldenMinimumStatus::resolution);
            d=next;fd=eval(d);
        }
    }
    return finish(GoldenMinimumStatus::budget);
}

} // namespace eez::daily
