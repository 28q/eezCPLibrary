#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalHadamard.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/RationalHadamard.hpp.html
#include "PolynomialTools.hpp"

namespace eez::daily::fps998 {
namespace hadamard_detail {
inline usize normalize(Fraction& f) {
    auto& [p,q]=f;
    p.trim();
    q.trim();
    if (q.empty() || q[0]==0) throw std::invalid_argument("Hadamard denominator constant");
    mint c=q[0].inv();
    p*=c;
    q*=c;
    return std::max(p.size(),q.size()-1);
}
inline Series root_sums(const Series& q,usize n) {
    // Q=prod(1-alpha_i x), so -Q'/Q has coefficients sum_i alpha_i^(k+1).
    return (-q.diff()).div(q,n);
}
} // namespace hadamard_detail

// Numerator and denominator of sum_k [x^k](P/Q) [x^k](R/S) x^k.
// No factorization is needed. The result need not be reduced.
inline Fraction rational_hadamard(Fraction f,Fraction g) {
    const usize a=hadamard_detail::normalize(f),b=hadamard_detail::normalize(g);
    if (f.first.empty() || g.first.empty()) return {{},{1}};
    // The recurrence starts after max(deg Q, size P) terms, including any
    // polynomial prefix. If one factor is a polynomial the output is finite.
    const usize da=f.second.size()-1,db=g.second.size()-1;
    const bool finite_f=!da,finite_g=!db;
    usize n;
    if (finite_f || finite_g) {
        n=finite_f && finite_g ? std::min(a,b) : (finite_f ? a : b);
        if (n>ntt998::max_size/2) throw std::length_error("Hadamard length");
    } else {
        const usize prefix=std::max(a-da,b-db);
        const usize limit=ntt998::max_size/2-1;
        if (prefix>limit || da>(limit-prefix)/db) throw std::length_error("Hadamard order");
        n=da*db+prefix;
    }
    auto p=f.first.div(f.second,n);
    auto r=g.first.div(g.second,n);
    for (usize i=0; i<n; ++i) p[i]*=r[i];
    Series den{1};
    if (!finite_f && !finite_g) {
        // Pairwise products of characteristic roots give an annihilator.
        // Improper quotients only change the first 'prefix' terms.
        const usize d=da*db;
        auto u=hadamard_detail::root_sums(f.second,d);
        auto v=hadamard_detail::root_sums(g.second,d);
        for (usize i=0; i<d; ++i) u[i]*=-v[i];
        den=u.integral().exp(d+1);
        p=p.mul(den,n);
    }
    p.trim();
    return {std::move(p),std::move(den)};
}

// Coefficientwise multiplication by the index k via the Euler operator.
inline Fraction rational_euler(Fraction f) {
    hadamard_detail::normalize(f);
    auto& [p,q]=f;
    auto num=(p.diff()*q-p*q.diff())<<1;
    num.trim();
    return {std::move(num),q*q};
}

// Inclusive prefix sums and first differences, taking a[-1]=0.
inline Fraction rational_prefix(Fraction f) {
    hadamard_detail::normalize(f);
    f.second*=Series{1,-1};
    return f;
}
inline Fraction rational_difference(Fraction f) {
    hadamard_detail::normalize(f);
    f.first*=Series{1,-1};
    return f;
}
} // namespace eez::daily::fps998
