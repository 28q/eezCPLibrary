#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ImplicitSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ImplicitSystem.hpp.html
#include "SeriesJet.hpp"
#include "MatrixSeries.hpp"
#include "OnlineSeries.hpp"
#include "DifferentialSeries.hpp"

namespace eez::daily::fps998 {
using SeriesVector=std::vector<Series>;
using JetVector=std::vector<SeriesJet>;

struct SeriesJacobian {
    SeriesVector values;
    SeriesMatrix jacobian;
};

// Differentiate only in y, treating x as a parameter. Rectangular systems allowed.
template<class Func>
SeriesJacobian series_jacobian(Func&& f,const SeriesVector& y,usize n) {
    JetVector vars;
    for (usize i=0; i<y.size(); ++i) vars.push_back(SeriesJet::variable(y[i],n,i,y.size()));
    const auto x=SeriesJet::constant({0,1},n);
    const auto result=f(x,std::as_const(vars));
    SeriesJacobian out;
    for (const auto& z:result) {
        if (z.size()!=n || (z.dim() && z.dim()!=y.size()))
            throw std::invalid_argument("Jacobian shape");
        out.values.push_back(z.value());
        auto& row=out.jacobian.emplace_back();
        for (usize j=0; j<y.size(); ++j) row.push_back(z.partial(j));
    }
    return out;
}

// Solve F(x,y)=0. At precision m the residual is divisible by x^m,
// so the linear solve needs only the next (at most m) coefficients.
template<class Func>
SeriesVector implicit_system(Func&& f,const Series& initial,usize n) {
    const usize d=initial.size();
    if (!d) throw std::invalid_argument("empty implicit system");
    SeriesVector y(d,Series(n ? 1 : 0));
    if (!n) return y;
    for (usize i=0; i<d; ++i) y[i][0]=initial[i];
    for (usize m=1;;) {
        const usize len=std::min(m,n-m);
        auto [res,jac]=series_jacobian(f,y,m+len);
        if (res.size()!=d) throw std::invalid_argument("expected square implicit system");
        for (const auto& v:res)
            if (v[0]!=0) throw std::invalid_argument("inconsistent initial value");
        if (!len) {
            matrix_inv(jac,1);
            break;
        }
        SeriesMatrix rhs(d);
        for (usize i=0; i<d; ++i) rhs[i].push_back(-(res[i]>>m));
        const auto correction=matrix_solve(jac,rhs,len);
        for (usize i=0; i<d; ++i)
            y[i].insert(y[i].end(),correction[i][0].begin(),correction[i][0].end());
        m+=len;
        if (m==n) break;
    }
    return y;
}

template<class Func>
Series implicit_series(Func&& f,mint y0,usize n) {
    auto system=[&](const SeriesJet& x,const JetVector& y){ return JetVector{f(x,y[0])}; };
    return implicit_system(system,{y0},n)[0];
}

// y'=A(x)y+b(x). Coefficient t+1 uses only y[0..t]. Maintain one
// semi-relaxed product for every nonzero entry of A.
inline SeriesVector linear_ode_system(const SeriesMatrix& a,const SeriesVector& b,
                                      const Series& initial,usize n) {
    const usize d=initial.size();
    if (!d || a.size()!=d || b.size()!=d)
        throw std::invalid_argument("ODE system dimensions");
    if (n>ntt998::max_size/2) throw std::length_error("ODE system precision");
    SeriesVector y(d,Series(n));
    struct Edge { usize j; SemiRelaxedConvolution product; };
    std::vector<std::vector<Edge>> terms(d);
    for (usize i=0; i<d; ++i) {
        if (a[i].size()!=d) throw std::invalid_argument("ODE matrix dimensions");
        if (!n) continue;
        y[i][0]=initial[i];
        for (usize j=0; j<d; ++j) {
            auto k=a[i][j].pre(std::min(n-1,a[i][j].size()));
            k.trim();
            if (!k.empty()) terms[i].push_back({j,SemiRelaxedConvolution(std::move(k))});
        }
    }
    Series inv(n);
    for (usize t=1; t<n; ++t) {
        inv[t]=t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t];
        for (usize i=0; i<d; ++i) {
            mint v=b[i].coeff(t-1);
            for (auto& e:terms[i]) v+=e.product.push(y[e.j][t-1]);
            y[i][t]=v*inv[t];
        }
    }
    return y;
}

// y'=F(x,y). Linearize at the previous approximation; the error squared
// has order >=2m, so a linear initial-value problem gives the next block.
template<class Func>
SeriesVector ode_system(Func&& f,const Series& initial,usize n) {
    const usize d=initial.size();
    if (!d) throw std::invalid_argument("empty ODE system");
    SeriesVector y(d,Series(n ? 1 : 0));
    if (!n) return y;
    for (usize i=0; i<d; ++i) y[i][0]=initial[i];
    for (usize m=1; m<n;) {
        const usize next=m+std::min(m,n-m);
        auto [b,a]=series_jacobian(f,y,next-1);
        if (b.size()!=d) throw std::invalid_argument("ODE output dimension");
        for (usize i=0; i<d; ++i)
            for (usize j=0; j<d; ++j) b[i]-=a[i][j].mul(y[j],next-1);
        y=linear_ode_system(a,b,initial,next);
        m=next;
    }
    return y;
}

template<class Func>
Series ode_auto(Func&& f,mint y0,usize n) {
    return solve_ode([&](const Series& y,usize m) {
        auto z=f(SeriesJet::constant({0,1},m),SeriesJet::variable(y,m));
        return std::pair{z.value(),z.partial(0)};
    },y0,n);
}
} // namespace eez::daily::fps998
