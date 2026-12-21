#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialTools.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialTools.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

struct PolynomialBezout { Series gcd,x,y; };

namespace euclid_detail {
struct Matrix {
    Series a{1},b{},c{},d{1};

    // Left multiplication by the Euclidean step [0 1; 1 -q].
    void step(const Series& q) {
        a-=q*c;
        b-=q*d;
        a.trim();
        b.trim();
        a.swap(c);
        b.swap(d);
    }
    void apply(Series& f,Series& g) const {
        auto u=a*f+b*g,v=c*f+d*g;
        u.trim();
        v.trim();
        f=std::move(u);
        g=std::move(v);
    }
    Matrix operator*(const Matrix& r) const {
        Matrix m{a*r.a+b*r.c,a*r.b+b*r.d,c*r.a+d*r.c,c*r.b+d*r.d};
        m.a.trim();
        m.b.trim();
        m.c.trim();
        m.d.trim();
        return m;
    }
};

// Preconditions: deg f > deg g. Stop at the first pair with deg g < k,
// where k=ceil(deg(f_initial)/2). Only high coefficients determine the
// early quotients, so recurse on truncated polynomials and lift the matrix.
inline Matrix half(Series f,Series g) {
    const usize k=f.size()/2;
    if (g.size()<=k) return {};
    if (f.size()<=64) {
        Matrix m;
        while (g.size()>k) {
            auto [q,r]=f.divmod(g);
            m.step(q);
            f=std::move(g);
            g=std::move(r);
        }
        return m;
    }
    auto m=half(f>>k,g>>k);
    m.apply(f,g);
    if (g.size()<=k) return m;
    auto [q,r]=f.divmod(g);
    m.step(q);
    if (r.size()<=k) return m;
    // The shifted degree of g is twice the remaining degree drop.
    const usize shift=2*k-(g.size()-1);
    return half(g>>shift,r>>shift)*m;
}

template<bool extended>
PolynomialBezout run(Series a,Series b) {
    a.trim();
    b.trim();
    Matrix m;
    while (!b.empty()) {
        if (a.size()>64 && a.size()>b.size() && b.size()>a.size()/2) {
            auto h=half(a,b);
            h.apply(a,b);
            if constexpr (extended) m=h*m;
            if (b.empty()) break;
        }
        auto [q,r]=a.divmod(b);
        if constexpr (extended) m.step(q);
        a=std::move(b);
        b=std::move(r);
    }
    if (a.empty()) return {};
    const mint s=a.back().inv();
    a*=s;
    if constexpr (extended) return {std::move(a),m.a*s,m.b*s};
    return {std::move(a),{},{}};
}
} // namespace euclid_detail

inline PolynomialBezout extgcd(Series a,Series b) {
    return euclid_detail::run<true>(std::move(a),std::move(b));
}
inline Series gcd(Series a,Series b) {
    return euclid_detail::run<false>(std::move(a),std::move(b)).gcd;
}
inline std::optional<Series> inv_mod(Series a,Series m) {
    m.trim();
    if (m.empty()) throw std::invalid_argument("zero polynomial modulus");
    if (m.size()==1) return Series{};
    auto r=extgcd(std::move(a),m);
    if (r.gcd.size()!=1) return std::nullopt;
    return r.x%m;
}
struct PolynomialCongruence { Series residue,modulus; };

// All solutions of a*x = b mod m, represented modulo the monic m/gcd(a,m).
inline std::optional<PolynomialCongruence> solve_congruence(Series a,Series b,Series m) {
    m.trim();
    if (m.empty()) throw std::invalid_argument("zero polynomial modulus");
    const mint scale=m.back().inv();
    auto [g,u,v]=extgcd(std::move(a),m);
    auto [rhs,r]=b.divmod(g);
    if (!r.empty()) return std::nullopt;
    auto mod=m.divmod(g).first*scale;
    return PolynomialCongruence{(rhs*u)%mod,std::move(mod)};
}

inline std::optional<PolynomialCongruence>
polynomial_crt(std::span<const PolynomialCongruence> equations) {
    if (equations.empty()) return PolynomialCongruence{{},{1}};
    if (equations.size()==1) {
        auto [r,m]=equations[0];
        m.trim();
        if (m.empty()) throw std::invalid_argument("zero polynomial modulus");
        m/=m.back();
        return PolynomialCongruence{r%m,std::move(m)};
    }
    const auto mid=equations.size()/2;
    auto a=polynomial_crt(equations.first(mid));
    auto b=polynomial_crt(equations.subspan(mid));
    if (!a || !b) return std::nullopt;
    auto t=solve_congruence(a->modulus,b->residue-a->residue,std::move(b->modulus));
    if (!t) return std::nullopt;
    // deg(t.residue)<deg(t.modulus), so the result is already reduced.
    return PolynomialCongruence{a->residue+a->modulus*t->residue,a->modulus*t->modulus};
}

inline Series pow_mod(Series a,std::uint64_t k,Series m) {
    m.trim();
    if (m.empty()) throw std::invalid_argument("zero polynomial modulus");
    if (m.size()==1) return {};
    if (!k) return {1};
    const usize d=m.size()-1;
    if (a.size()>d) a=a%m;
    const auto rec=m.rev().inv(d);
    // Products of reduced inputs have degree <2d. Reuse the reversed inverse.
    auto reduce=[&](Series f) {
        if (f.size()>d) {
            auto q=f.rev().mul(rec,f.size()-d).rev();
            f-=q*m;
            f.resize(d);
        }
        f.trim();
        return f;
    };
    Series r{1};
    for (; k; k>>=1) {
        if (k&1) r=reduce(r*a);
        if (k>1) a=reduce(a*a);
    }
    return r;
}

// A single recurrence jump gives a linear combination of d consecutive
// coefficients. Sliding this functional over the initial prefix gives the window.
inline Series rational_window(Series p,Series q,std::uint64_t start,usize count) {
    if (q.coeff(0)==0) throw std::invalid_argument("denominator constant");
    if (!count) return {};
    if (count>ntt998::max_size/2) throw std::length_error("window length");
    q.trim();
    p.trim();
    Series ans(count);
    if (p.size()>=q.size()) {
        auto [poly,rem]=p.divmod(q);
        if (start<poly.size())
            std::copy_n(poly.begin()+start,std::min(count,poly.size()-usize(start)),ans.begin());
        p=std::move(rem);
    }
    if (p.empty()) return ans;
    const usize d=q.size()-1;
    if (d>ntt998::max_size/2-count+1) throw std::length_error("window order");
    Series shift=pow_mod({0,1},start,q.rev());
    if (shift.empty()) return ans;
    auto t=p.div(q,count+shift.size()-1)*shift.rev();
    for (usize i=0; i<count; ++i) ans[i]+=t[i+shift.size()-1];
    return ans;
}

// Sum P_i/Q_i by a balanced tree. No cancellation is performed.
using Fraction=std::pair<Series,Series>;
inline Fraction sum_rational(std::span<const Fraction> a) {
    if (a.empty()) return {{},{1}};
    if (a.size()==1) {
        if (std::all_of(a[0].second.begin(),a[0].second.end(),[](mint x){return x==0;}))
            throw std::invalid_argument("zero rational denominator");
        return a[0];
    }
    auto [p,q]=sum_rational(a.first(a.size()/2));
    auto [r,s]=sum_rational(a.subspan(a.size()/2));
    return {p*s+r*q,q*s};
}

// [x^k] sum_i 1/(1-a_i*x) = sum_i a_i^k, including k=0.
inline Series power_sums(std::span<const mint> a,usize degree) {
    if (degree>=ntt998::max_size/2) throw std::length_error("power sum degree");
    if (a.empty()) return Series(degree+1);
    auto product=[&](auto& self,std::span<const mint> v)->Series {
        if (v.size()==1) return {1,-v[0]};
        auto h=v.size()/2;
        auto p=self(self,v.first(h))*self(self,v.subspan(h));
        if (p.size()>degree+1) p.resize(degree+1);
        return p;
    };
    auto f=product(product,a);
    Series r=-(f.log(degree+1).diff()<<1);
    r[0]=mint(a.size());
    return r;
}
} // namespace eez::daily::fps998
