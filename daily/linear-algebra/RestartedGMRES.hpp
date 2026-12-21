#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RestartedGMRES.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RestartedGMRES.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class GMRESStatus { converged,iteration_limit,breakdown };
struct GMRESOptions {
    std::size_t restart=30,max_iterations=300;
    long double relative_tolerance=1e-10L,absolute_tolerance=0;
};
struct GMRESResult {
    std::vector<long double> x;
    long double residual_norm;
    std::size_t iterations=0,applications=0;
    GMRESStatus status=GMRESStatus::breakdown;
};

template<class Apply>
GMRESResult restarted_gmres(Apply&& apply,std::span<const long double> b,
                            GMRESOptions options={},std::span<const long double> initial={}) {
    using R=long double;
    using V=std::vector<R>;
    const auto n=b.size();
    if ((!initial.empty()&&initial.size()!=n)||!options.restart||
        !(options.relative_tolerance>=0&&options.relative_tolerance<1)||
        !std::isfinite(options.absolute_tolerance)||options.absolute_tolerance<0)
        throw std::invalid_argument("invalid GMRES options");
    const auto finite=[](std::span<const R> v) {
        return std::all_of(v.begin(),v.end(),[](R x){return std::isfinite(x);});
    };
    if (!finite(b)||!finite(initial)) throw std::invalid_argument("nonfinite GMRES input");
    const auto norm=[](std::span<const R> v) {
        R s=0;
        for (const auto x:v) s=std::hypot(s,x);
        return s;
    };
    GMRESResult out{V(n),std::numeric_limits<R>::infinity()};
    if (!initial.empty()) std::copy(initial.begin(),initial.end(),out.x.begin());
    if (!n) { out.residual_norm=0;out.status=GMRESStatus::converged;return out; }
    const auto bnorm=norm(b);
    if (!std::isfinite(bnorm)) return out;
    const R tolerance=std::max(options.absolute_tolerance,options.relative_tolerance*bnorm);
    const auto product=[&](std::span<const R> x) {
        V v=apply(x);
        ++out.applications;
        if (v.size()!=n) throw std::invalid_argument("GMRES callback size");
        return v;
    };
    V r(n);
    const auto measure=[&](std::span<const R> x) {
        auto ax=product(x);
        for (std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];
        return finite(r)?norm(r):std::numeric_limits<R>::infinity();
    };
    out.residual_norm=measure(out.x);
    if (!std::isfinite(out.residual_norm)) return out;
    if (out.residual_norm<=tolerance) { out.status=GMRESStatus::converged;return out; }
    const auto m=std::min({n,options.restart,options.max_iterations});
    if (!m) { out.status=GMRESStatus::iteration_limit;return out; }

    std::vector<V> basis(m+1,V(n)),h(m+1,V(m));
    V c(m),s(m),g(m+1),z(m);
    while (out.iterations<options.max_iterations) {
        for (std::size_t i=0;i<n;++i) basis[0][i]=r[i]/out.residual_norm;
        g[0]=out.residual_norm;
        std::size_t used=0;
        bool closed=false;
        for (std::size_t j=0;j<m&&out.iterations<options.max_iterations;++j) {
            V w=product(basis[j]);
            ++out.iterations;
            if (!finite(w)) return out;
            for (std::size_t k=0;k<=j;++k) h[k][j]=0;
            // Two MGS passes help keep the Krylov basis orthogonal.
            for (int pass=0;pass<2;++pass)
                for (std::size_t k=0;k<=j;++k) {
                    R dot=0;
                    for (std::size_t i=0;i<n;++i) dot=std::fma(w[i],basis[k][i],dot);
                    h[k][j]+=dot;
                    for (std::size_t i=0;i<n;++i) w[i]=std::fma(-dot,basis[k][i],w[i]);
                }
            const R next=norm(w);
            if (!finite(w)||!std::isfinite(next)) return out;
            closed=next==0;
            h[j+1][j]=next;
            if (!closed) for (std::size_t i=0;i<n;++i) basis[j+1][i]=w[i]/next;
            for (std::size_t k=0;k<j;++k) {
                const R p=h[k][j],q=h[k+1][j];
                h[k][j]=c[k]*p+s[k]*q;
                h[k+1][j]=c[k]*q-s[k]*p;
            }
            const R d=std::hypot(h[j][j],h[j+1][j]);
            if (!(d>0)||!std::isfinite(d)) return out;
            c[j]=h[j][j]/d;
            s[j]=h[j+1][j]/d;
            h[j][j]=d;
            g[j+1]=-s[j]*g[j];
            g[j]=c[j]*g[j];
            ++used;
            if (closed||std::abs(g[j+1])<=tolerance) break;
        }
        for (std::size_t i=used;i-->0;) {
            R value=g[i];
            for (std::size_t j=i+1;j<used;++j) value=std::fma(-h[i][j],z[j],value);
            z[i]=value/h[i][i];
        }
        V trial=out.x;
        for (std::size_t j=0;j<used;++j)
            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(z[j],basis[j][i],trial[i]);
        if (!finite(trial)) return out;
        const R residual=measure(trial);
        if (!std::isfinite(residual)) return out;
        const bool stagnant=trial==out.x;
        out.x=std::move(trial);
        out.residual_norm=residual;
        if (residual<=tolerance) { out.status=GMRESStatus::converged;return out; }
        if (closed||stagnant) return out;
    }
    out.status=GMRESStatus::iteration_limit;
    return out;
}

} // namespace eez::daily
