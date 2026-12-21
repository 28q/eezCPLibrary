#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PreconditionedConjugateGradient.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PreconditionedConjugateGradient.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
enum class ConjugateGradientStatus { Converged, IterationLimit, Breakdown };
struct ConjugateGradientOptions {
    long double relative_tolerance=1e-10L,absolute_tolerance=0;
    std::size_t max_iterations=1000,residual_refresh=64;
};
struct ConjugateGradientResult {
    std::vector<long double> x;
    long double residual_norm;
    std::size_t iterations;
    ConjugateGradientStatus status;
};

// A and the inverse preconditioner must both be symmetric positive definite.
template<class Apply,class ApplyInverse>
ConjugateGradientResult preconditioned_conjugate_gradient(
    Apply apply,ApplyInverse precondition,std::span<const long double> b,
    ConjugateGradientOptions options={},std::span<const long double> initial={}) {
    using R=long double;
    using V=std::vector<R>;
    using S=ConjugateGradientStatus;
    const auto n=b.size();
    if((!initial.empty() && initial.size()!=n) ||
        !(options.relative_tolerance>=0 && options.relative_tolerance<1) ||
        !(options.absolute_tolerance>=0 && std::isfinite(options.absolute_tolerance)))
        throw std::invalid_argument("invalid conjugate gradient options");
    const auto finite=[](std::span<const R> v) {
        return std::all_of(v.begin(),v.end(),[](R x){return std::isfinite(x);});
    };
    if(!finite(b) || !finite(initial)) throw std::invalid_argument("nonfinite conjugate gradient input");
    const auto norm=[](std::span<const R> v) {
        R s=0;
        for(auto x:v) s=std::hypot(s,x);
        return s;
    };
    const auto dot=[](std::span<const R> a,std::span<const R> c) {
        R s=0;
        for(std::size_t i=0;i<a.size();++i) s=std::fma(a[i],c[i],s);
        return s;
    };
    V x(n,0),r(n),p(n),next(n);
    if(!initial.empty()) std::copy(initial.begin(),initial.end(),x.begin());
    if(!n) return {std::move(x),0,0,S::Converged};
    const auto target=options.absolute_tolerance+options.relative_tolerance*norm(b);
    std::size_t completed=0;
    R residual=std::numeric_limits<R>::infinity();
    const auto refresh=[&] {
        const auto ax=apply(std::span<const R>(x));
        if(ax.size()!=n) throw std::invalid_argument("CG matrix callback size");
        for(std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];
        residual=finite(r)?norm(r):std::numeric_limits<R>::infinity();
        return std::isfinite(residual);
    };
    if(!std::isfinite(target) || !refresh()) return {std::move(x),residual,0,S::Breakdown};
    R previous_rho=0;
    bool restart=true;
    while(residual>target && completed<options.max_iterations) {
        const auto z=precondition(std::span<const R>(r));
        if(z.size()!=n) throw std::invalid_argument("CG preconditioner callback size");
        const auto rho=dot(r,z);
        if(!(rho>0 && std::isfinite(rho))) break;
        const auto beta=restart?R{0}:rho/previous_rho;
        if(!std::isfinite(beta)) break;
        for(std::size_t i=0;i<n;++i) p[i]=restart?z[i]:z[i]+beta*p[i];
        if(!finite(p)) break;
        const auto ap=apply(std::span<const R>(p));
        if(ap.size()!=n) throw std::invalid_argument("CG matrix callback size");
        const auto denom=dot(p,ap);
        if(!(denom>0 && std::isfinite(denom))) break;
        const auto alpha=rho/denom;
        if(!(alpha>0 && std::isfinite(alpha))) break;
        for(std::size_t i=0;i<n;++i) next[i]=std::fma(alpha,p[i],x[i]);
        if(!finite(next)) break;
        for(std::size_t i=0;i<n;++i) r[i]=std::fma(-alpha,ap[i],r[i]);
        x.swap(next);++completed;
        if(!finite(r)) break;
        residual=norm(r);
        restart=residual<=target || (options.residual_refresh && completed%options.residual_refresh==0);
        if(restart && !refresh()) break;
        previous_rho=rho;
    }
    if(!refresh()) return {std::move(x),residual,completed,S::Breakdown};
    const auto status=residual<=target?S::Converged:
        completed==options.max_iterations?S::IterationLimit:S::Breakdown;
    return {std::move(x),residual,completed,status};
}

template<class Apply>
ConjugateGradientResult conjugate_gradient(Apply apply,std::span<const long double> b,
    ConjugateGradientOptions options={},std::span<const long double> initial={}) {
    return preconditioned_conjugate_gradient(std::move(apply),
        [](std::span<const long double> x) { return x; },b,options,initial);
}

}  // namespace eez::daily
