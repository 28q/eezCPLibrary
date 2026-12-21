#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ComplexPolynomialRoots.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ComplexPolynomialRoots.hpp.html
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstddef>
#include <limits>
#include <numbers>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

enum class ComplexRootsStatus { converged,iteration_limit,breakdown };
struct ComplexRootsOptions {
    std::size_t max_iterations=240;
    long double tolerance=1e-12L;
};
struct ComplexPolynomialRoots {
    std::vector<std::complex<long double>> roots;
    long double max_scaled_relative_residual=0;
    std::size_t iterations=0;
    ComplexRootsStatus status=ComplexRootsStatus::breakdown;
};

// Aberth-Ehrlich approximation of all roots, with one global power-of-two scaling.
inline ComplexPolynomialRoots complex_polynomial_roots(
        std::span<const std::complex<long double>> coefficients,ComplexRootsOptions options={}) {
    using R=long double;
    using C=std::complex<R>;
    if (!(options.tolerance>0&&options.tolerance<1))
        throw std::invalid_argument("invalid complex root tolerance");
    const auto finite=[](C z){return std::isfinite(z.real())&&std::isfinite(z.imag());};
    for (const auto z:coefficients)
        if (!finite(z)) throw std::invalid_argument("nonfinite polynomial coefficient");
    auto end=coefficients.size();
    while (end&&coefficients[end-1]==C{}) --end;
    if (!end) throw std::invalid_argument("zero polynomial has no finite root list");
    if (end>257) throw std::length_error("complex root degree exceeds 256");
    std::size_t zeros=0;
    while (coefficients[zeros]==C{}) ++zeros;
    const auto a=coefficients.subspan(zeros,end-zeros);
    const auto n=a.size()-1;
    ComplexPolynomialRoots result;
    if (!n) {
        result.roots.resize(zeros);
        result.status=ComplexRootsStatus::converged;
        return result;
    }

    const auto component_scale=[](C z){return std::max(std::abs(z.real()),std::abs(z.imag()));};
    const auto log_abs=[&](C z) {
        const auto s=component_scale(z);
        return std::log2(s)+std::log2(std::abs(z/s));
    };
    const auto direction=[&](C z) {
        const auto w=z/component_scale(z);
        return w/std::abs(w);
    };
    const R leading_log=log_abs(a.back());
    const C leading_dir=direction(a.back());
    R e=-std::numeric_limits<R>::infinity();
    for (std::size_t i=0;i<n;++i) if (a[i]!=C{})
        e=std::max(e,(log_abs(a[i])-leading_log)/static_cast<R>(n-i));
    const int scale_exponent=static_cast<int>(std::ceil(e));
    std::vector<C> q(n+1);
    q.back()=1;
    for (std::size_t i=0;i<n;++i) if (a[i]!=C{}) {
        const R amplitude=std::exp2(log_abs(a[i])-leading_log-static_cast<R>(scale_exponent)*(n-i));
        q[i]=amplitude*(direction(a[i])*std::conj(leading_dir));
        if (q[i]==C{}||!finite(q[i])) return result;
    }

    const auto evaluate=[&](C z,C& p,C& derivative) {
        const R abs_z=std::abs(z);
        R reference=1;
        p=1;derivative=0;
        for (std::size_t i=n;i-->0;) {
            derivative=derivative*z+p;
            p=p*z+q[i];
            reference=reference*abs_z+std::abs(q[i]);
        }
        return std::abs(p)/reference;
    };
    std::vector<C> roots(n),next(n);
    const auto finish=[&](ComplexRootsStatus status) {
        result.status=status;
        result.roots.assign(zeros,C{});
        for (const auto z:roots) {
            C p,d;
            const R residual=evaluate(z,p,d);
            result.max_scaled_relative_residual=std::isfinite(residual)
                ?std::max(result.max_scaled_relative_residual,residual):std::numeric_limits<R>::infinity();
            const C x(std::scalbn(z.real(),scale_exponent),std::scalbn(z.imag(),scale_exponent));
            if (!finite(x)||(x==C{}&&z!=C{})) {
                result.roots.clear();
                result.status=ComplexRootsStatus::breakdown;
                return result;
            }
            result.roots.push_back(x);
        }
        return result;
    };
    if (n==1) { roots[0]=-q[0];return finish(ComplexRootsStatus::converged); }
    for (std::size_t i=0;i<n;++i) {
        const R angle=2*std::numbers::pi_v<R>*(static_cast<R>(i)+0.375L)/n;
        roots[i]=std::polar(1.75L,angle);
    }
    for (std::size_t step=0;step<options.max_iterations;++step) {
        bool converged=true;
        ++result.iterations;
        for (std::size_t i=0;i<n;++i) {
            const C z=roots[i];
            C p,derivative;
            const R residual=evaluate(z,p,derivative);
            if (!std::isfinite(residual)) return finish(ComplexRootsStatus::breakdown);
            if (p==C{}) {
                for (std::size_t j=0;j<n;++j)
                    if (j!=i&&z==roots[j]) return finish(ComplexRootsStatus::breakdown);
                next[i]=z;
                continue;
            }
            C repulsion{};
            for (std::size_t j=0;j<n;++j) if (i!=j) {
                const C diff=z-roots[j];
                if (diff==C{}) return finish(ComplexRootsStatus::breakdown);
                repulsion+=R{1}/diff;
            }
            const C denominator=derivative-p*repulsion;
            if (denominator==C{}||!finite(denominator)) return finish(ComplexRootsStatus::breakdown);
            C delta=p/denominator;
            if (!finite(delta)) return finish(ComplexRootsStatus::breakdown);
            const R size=std::abs(delta);
            if (size>options.tolerance*(1+std::abs(z))||residual>options.tolerance) converged=false;
            if (size>2) {
                // Scale first by a finite component if the complex norm overflowed.
                delta/=component_scale(delta);
                delta*=R{2}/std::abs(delta);
            }
            for (int k=0;k<16&&std::abs(z-delta)>4;++k) delta/=R{2};
            next[i]=z-delta;
            if (!finite(next[i])||std::abs(next[i])>4) return finish(ComplexRootsStatus::breakdown);
        }
        if (converged) return finish(ComplexRootsStatus::converged);
        roots.swap(next);
    }
    return finish(ComplexRootsStatus::iteration_limit);
}

} // namespace eez::daily
