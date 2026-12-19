#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

struct PolynomialBezout { Series gcd,x,y; };

// Classical extended Euclid. Use direct cancellation for short quotients.
inline PolynomialBezout extgcd(Series a,Series b) {
    a.trim();
    b.trim();
    Series x{1},y{},u{},v{1};
    while (!b.empty()) {
        Series q;
        if (a.size()>=b.size()) {
            q.resize(a.size()-b.size()+1);
            const mint inv=b.back().inv();
            while (a.size()>=b.size()) {
                const usize d=a.size()-b.size();
                q[d]=a.back()*inv;
                for (usize i=0; i<b.size(); ++i) a[d+i]-=q[d]*b[i];
                a.trim();
            }
        }
        a.swap(b);
        x-=u*q;
        y-=v*q;
        x.swap(u);
        y.swap(v);
    }
    if (a.empty()) return {};
    const mint s=a.back().inv();
    x.trim();
    y.trim();
    return {a*s,x*s,y*s};
}
inline Series gcd(Series a,Series b) {
    return extgcd(std::move(a),std::move(b)).gcd;
}
inline std::optional<Series> inv_mod(Series a,Series m) {
    m.trim();
    if (m.empty()) throw std::invalid_argument("zero polynomial modulus");
    if (m.size()==1) return Series{};
    auto r=extgcd(std::move(a),m);
    if (r.gcd.size()!=1) return std::nullopt;
    return r.x%m;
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
