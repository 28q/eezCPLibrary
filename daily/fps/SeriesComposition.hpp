#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SeriesComposition.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SeriesComposition.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// result[i] = sum_j a[i+j]*b[j] for every full window of length |b|.
inline Series middle_product(const Series& a,const Series& b) {
    if (b.empty()) throw std::invalid_argument("empty middle product kernel");
    if (a.size()<b.size()) return {};
    Series r=a*b.rev();
    return Series(r.begin()+b.size()-1,r.begin()+a.size());
}

namespace substitution_detail {
// Bivariate Bostan-Mori for [x^(N-1)] P(x)/(1-y*g(x)).
// A row for y^j has h coefficients in x, padded to 2h to avoid carries.
// Each step halves h, doubles the number of rows, and takes odd x powers
// of P Q(-x,y) and even x powers of Q Q(-x,y). At h=1, Q=1 since g(0)=0.
template<bool transpose>
Series transform(const Series& g,const Series& a,usize n) {
    if (!n) return {};
    if (g.coeff(0)!=0) throw std::invalid_argument("inner constant must vanish");
    if (n>ntt998::max_size/8) throw std::length_error("composition length");
    const usize N=std::bit_ceil(n);
    if (N==1) return a.pre(1);
    Series p(2*N),q(3*N);
    q[0]=1;
    for (usize i=0; i<std::min(n,g.size()); ++i) q[2*N+i]=-g[i];
    for (usize i=0; i<std::min(n,a.size()); ++i)
        p[transpose ? 2*i : N-1-i]=a[i];
    std::vector<Series> kernels;
    for (usize h=N; h>1; h/=2) {
        Series neg=q;
        for (usize i=1; i<neg.size(); i+=2) neg[i]=-neg[i];
        if constexpr (transpose) {
            kernels.push_back(std::move(neg));
        } else {
            auto prod=p*neg;
            for (usize j=0; j<2*N; j+=h)
                for (usize i=0; i<h/2; ++i) p[j+i]=prod[2*(j+i)+1];
            for (usize j=0; j<2*N; j+=h)
                std::fill(p.begin()+j+h/2,p.begin()+j+h,mint(0));
        }
        if (h>2) {
            auto prod=q*(transpose ? kernels.back() : neg);
            q.assign(2*N+h/2,0);
            for (usize j=0; j<=2*N; j+=h)
                for (usize i=0; i<h/2; ++i) q[j+i]=prod[2*(j+i)];
        }
    }
    if constexpr (!transpose) return p.even().pre(n);

    // Adjoint of each numerator step: scatter to the selected odd powers,
    // then correlate with the saved kernel and discard row padding.
    for (usize h=2; h<=N; h*=2) {
        Series w(4*N);
        for (usize j=0; j<2*N; j+=h)
            for (usize i=0; i<h/2; ++i) w[2*(j+i)+1]=p[j+i];
        auto& k=kernels.back();
        std::reverse(k.begin(),k.end());
        auto prod=w*k;
        p.assign(2*N,0);
        for (usize j=0; j<2*N; j+=2*h)
            for (usize i=0; i<h; ++i) p[j+i]=prod[k.size()-1+j+i];
        kernels.pop_back();
    }
    return Series(p.begin()+N-n,p.begin()+N).rev();
}
} // namespace substitution_detail

inline Series compose(const Series& f,const Series& g,usize n) {
    return substitution_detail::transform<true>(g,f,n);
}
inline Series power_projection(const Series& g,const Series& weight,usize n) {
    return substitution_detail::transform<false>(g,weight,n);
}
inline Series power_coefficients(const Series& g,const Series& a,usize d) {
    if (d>=ntt998::max_size/8) throw std::length_error("power coefficients degree");
    return power_projection(g,a.pre(d+1).rev(),d+1);
}

// For h=g^(-1) under composition, Lagrange inversion gives
// [t^(m-k)] (t/h(t))^m = m/k * [x^m] g(x)^k for k=1,...,m.
inline Series revert(const Series& g,usize n) {
    if (!n) return {};
    if (g.coeff(0)!=0) throw std::invalid_argument("reversion constant");
    if (n==1) return {0};
    if (g.coeff(1)==0) throw std::invalid_argument("reversion linear term");
    const usize m=n-1;
    Series p=power_coefficients(g,{1},m);
    p=(p>>1).integral();
    auto a=p.rev().pre(m);
    a/=a[0];
    return (a.pow(-mint(m).inv(),m)/g[1])<<1;
}

// [x^n] f(y(x)) for y=x*phi(y), valid also when phi(0)=0.
inline mint lagrange_inversion(const Series& f,const Series& phi,usize n) {
    if (!n) return f.coeff(0);
    if (n>ntt998::max_size/2) throw std::length_error("Lagrange degree");
    auto p=phi.pow(n,n);
    mint ans=0;
    for (usize i=1; i<=n && i<f.size(); ++i) ans+=f[i]*i*p[n-i];
    return ans*mint(n).inv();
}
} // namespace eez::daily::fps998
