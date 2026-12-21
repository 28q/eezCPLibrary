#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixFreeLSQR.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixFreeLSQR.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class LSQRStatus { residual_tolerance,stationary,iteration_limit,breakdown };
struct LSQROptions {
    std::size_t max_iterations=300,residual_refresh=8;
    long double relative_tolerance=1e-10L,absolute_residual=0,absolute_normal_residual=0;
};
struct LSQRResult {
    std::vector<long double> x;
    long double residual_norm,normal_residual_norm;
    std::size_t iterations=0,applications=0,transpose_applications=0;
    LSQRStatus status=LSQRStatus::breakdown;
};

// Solve min_x ||Ax-b||_2 from matrix-vector and transpose-vector callbacks.
template<class Apply,class ApplyTranspose>
LSQRResult matrix_free_lsqr(Apply&& apply,ApplyTranspose&& transpose,std::span<const long double> b,
    std::size_t columns,LSQROptions options={},std::span<const long double> initial={}) {
    using R=long double;
    using V=std::vector<R>;
    const auto m=b.size(),n=columns;
    const R inf=std::numeric_limits<R>::infinity();
    const auto nonnegative=[](R x){return std::isfinite(x)&&x>=0;};
    if ((!initial.empty()&&initial.size()!=n)||!options.residual_refresh||
        !(options.relative_tolerance>=0&&options.relative_tolerance<1)||
        !nonnegative(options.absolute_residual)||!nonnegative(options.absolute_normal_residual))
        throw std::invalid_argument("invalid LSQR options");
    const auto finite=[](std::span<const R> v) {
        return std::all_of(v.begin(),v.end(),[](R x){return std::isfinite(x);});
    };
    const auto norm=[](std::span<const R> v) {
        R s=0;
        for (const auto x:v) s=std::hypot(s,x);
        return s;
    };
    if (!finite(b)||!finite(initial)) throw std::invalid_argument("nonfinite LSQR input");
    LSQRResult out{V(n),inf,inf};
    if (!initial.empty()) std::copy(initial.begin(),initial.end(),out.x.begin());
    const R bnorm=norm(b);
    if (!std::isfinite(bnorm)) return out;
    const R tolerance=std::max(options.absolute_residual,options.relative_tolerance*bnorm);
    if (!m||!n) {
        out.residual_norm=bnorm;out.normal_residual_norm=0;
        out.status=bnorm<=tolerance?LSQRStatus::residual_tolerance:LSQRStatus::stationary;
        return out;
    }
    const auto a=[&](std::span<const R> x) {
        V y=apply(x);
        ++out.applications;
        if (y.size()!=m) throw std::invalid_argument("LSQR matrix callback size");
        return y;
    };
    const auto at=[&](std::span<const R> x) {
        V y=transpose(x);
        ++out.transpose_applications;
        if (y.size()!=n) throw std::invalid_argument("LSQR transpose callback size");
        return y;
    };
    const auto measure=[&](const V& candidate,V& r,V& g) {
        r=a(candidate);
        for (std::size_t i=0;i<m;++i) r[i]=b[i]-r[i];
        const R nr=finite(r)?norm(r):inf;
        if (!std::isfinite(nr)) return false;
        g=at(r);
        const R ng=finite(g)?norm(g):inf;
        if (!std::isfinite(ng)) return false;
        out.residual_norm=nr;
        out.normal_residual_norm=ng;
        return true;
    };
    V u,v;
    if (!measure(out.x,u,v)) return out;
    const R normal_tolerance=std::max(options.absolute_normal_residual,
                                      options.relative_tolerance*out.normal_residual_norm);
    const auto done=[&] {
        if (out.residual_norm<=tolerance) { out.status=LSQRStatus::residual_tolerance;return true; }
        if (out.normal_residual_norm<=normal_tolerance) { out.status=LSQRStatus::stationary;return true; }
        return false;
    };
    if (done()) return out;
    if (!options.max_iterations) { out.status=LSQRStatus::iteration_limit;return out; }
    R beta=out.residual_norm,alpha=out.normal_residual_norm/beta;
    if (!std::isfinite(alpha)||!(alpha>0)) return out;
    for (auto& x:u) x/=beta;
    for (auto& x:v) x/=out.normal_residual_norm;
    V w=v,candidate=out.x;
    R rho_bar=alpha,phi_bar=beta;

    while (out.iterations<options.max_iterations) {
        V next_u=a(v);
        ++out.iterations;
        for (std::size_t i=0;i<m;++i) next_u[i]=std::fma(-alpha,u[i],next_u[i]);
        if (!finite(next_u)) return out;
        beta=norm(next_u);
        if (!std::isfinite(beta)) return out;
        V next_v(n);
        if (beta) {
            for (auto& x:next_u) x/=beta;
            next_v=at(next_u);
            for (std::size_t i=0;i<n;++i) next_v[i]=std::fma(-beta,v[i],next_v[i]);
        }
        if (!finite(next_v)) return out;
        alpha=norm(next_v);
        if (!std::isfinite(alpha)) return out;
        if (alpha) for (auto& x:next_v) x/=alpha;

        const R rho=std::hypot(rho_bar,beta);
        if (!(rho>0)||!std::isfinite(rho)) return out;
        const R c=rho_bar/rho,s=beta/rho,theta=s*alpha,phi=c*phi_bar;
        rho_bar=-c*alpha;
        phi_bar=s*phi_bar;
        for (std::size_t i=0;i<n;++i) {
            candidate[i]=std::fma(phi/rho,w[i],candidate[i]);
            w[i]=std::fma(-theta/rho,w[i],next_v[i]);
        }
        if (!finite(candidate)||!finite(w)) return out;
        u.swap(next_u);
        v.swap(next_v);
        const bool closed=!alpha||!beta;
        if (closed||out.iterations==options.max_iterations||
            out.iterations%options.residual_refresh==0||std::abs(phi_bar)<=tolerance||
            alpha*std::abs(s*phi)<=normal_tolerance) {
            V r,g;
            if (!measure(candidate,r,g)) return out;
            out.x=candidate;
            if (done()||closed) return out;
        }
    }
    out.status=LSQRStatus::iteration_limit;
    return out;
}

} // namespace eez::daily
