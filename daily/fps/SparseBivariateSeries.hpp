#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SparseBivariateSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

// A sparse operand in F[x,y]/(x^h,y^w). Results are dense, [x^i y^j] at i*w+j.
template<class F> class SparseBivariateSeries {
public:
    using size_type=std::size_t;
    using Poly=std::vector<F>;
    struct Term { size_type x,y; F value; };
private:
    size_type h,w;
    std::vector<Term> tail;
    F c=F(0);
    enum class Op { divide, log, exp, power };

    static F inverse_of(F x) {
        if (x==F(0)) throw std::domain_error("sparse bivariate FPS: nonunit");
        const F u=[&] { if constexpr(requires { x.inv(); }) return x.inv(); else return F(1)/x; }();
        if (!(u*x==F(1))) throw std::domain_error("sparse bivariate FPS: nonunit");
        return u;
    }
    static F scalar_power(F x,std::uint64_t n) {
        F v(1);
        while (n) { if (n&1) v=v*x; n>>=1; if (n) x=x*x; }
        return v;
    }
    static Poly inverse_indices(size_type n) {
        Poly v(n,F(1));
        for (size_type i=1;i<n;++i) v[i]=v[i-1]*F(i);
        F r=inverse_of(v.back());
        for (size_type i=n-1;i>0;--i) { v[i]=v[i-1]*r; r=r*F(i); }
        return v;
    }

    template<Op op> Poly solve(Poly a,F alpha,F inv_c) const {
        if (tail.empty()) {
            if constexpr(op==Op::divide) for (auto& x:a) x=x*inv_c;
            return a;
        }
        Poly inv;
        if constexpr(op!=Op::divide) inv=inverse_indices(std::max(h,w));
        for (size_type i=0;i<h;++i) for (size_type j=0;j<w;++j) {
            const size_type idx=i*w+j;
            if constexpr(op!=Op::divide) if (!idx) continue;
            // Use x*d/dx for i>0; the x=0 row only needs y*d/dy.
            const size_type d=i?i:j;
            F sum(0);
            for (const auto& t:tail) {
                if (t.x>i) break;
                if (t.y>j) continue;
                F v=t.value*a[(i-t.x)*w+j-t.y];
                if constexpr(op==Op::divide) sum=sum-v;
                else {
                    const auto u=i?t.x:t.y;
                    if constexpr(op==Op::log) sum=sum-F(d-u)*v;
                    if constexpr(op==Op::exp) sum=sum+F(u)*v;
                    if constexpr(op==Op::power) sum=sum+(alpha*F(u)-F(d-u))*v;
                }
            }
            if constexpr(op==Op::divide) a[idx]=(a[idx]+sum)*inv_c;
            if constexpr(op==Op::log) a[idx]=a[idx]+sum*inv[d];
            if constexpr(op==Op::exp) a[idx]=sum*inv[d];
            if constexpr(op==Op::power) a[idx]=sum*inv[d]*inv_c;
        }
        return a;
    }
    Poly constant(F value) const {
        Poly a(h*w,F(0)); if (!a.empty()) a[0]=value; return a;
    }
public:
    SparseBivariateSeries(size_type height,size_type width,std::span<const Term> terms)
        : h(height),w(width),tail(terms.begin(),terms.end()) {
        if (w && h>std::numeric_limits<size_type>::max()/w) throw std::length_error("sparse bivariate FPS: shape");
        for (const auto& t:tail) if (t.x>=h || t.y>=w) throw std::invalid_argument("sparse bivariate FPS: term outside shape");
        const auto less=[](const Term& a,const Term& b) { return std::tie(a.x,a.y)<std::tie(b.x,b.y); };
        if (!std::is_sorted(tail.begin(),tail.end(),less)) std::sort(tail.begin(),tail.end(),less);
        size_type n=0;
        for (const auto& t:tail) {
            if (!t.x && !t.y) c=c+t.value;
            else if (n && t.x==tail[n-1].x && t.y==tail[n-1].y) tail[n-1].value=tail[n-1].value+t.value;
            else tail[n++]=t;
        }
        tail.resize(n);
        std::erase_if(tail,[](const Term& t){return t.value==F(0);});
    }
    // Dense numerator divided by this sparse denominator.
    Poly divide(std::span<const F> numerator) const {
        if (numerator.size()!=h*w) throw std::invalid_argument("sparse bivariate FPS: numerator shape");
        if (numerator.empty()) return {};
        return solve<Op::divide>(Poly(numerator.begin(),numerator.end()),F(0),inverse_of(c));
    }
    Poly inverse() const {
        if (!h||!w) return {};
        return solve<Op::divide>(constant(F(1)),F(0),inverse_of(c));
    }
    Poly log() const {
        if (!h||!w) return {};
        if (!(c==F(1))) throw std::invalid_argument("sparse bivariate FPS: log constant");
        Poly r=constant(F(0)); for (const auto& t:tail) r[t.x*w+t.y]=t.value;
        return solve<Op::log>(std::move(r),F(0),F(1));
    }
    Poly exp() const {
        if (!h||!w) return {};
        if (!(c==F(0))) throw std::invalid_argument("sparse bivariate FPS: exp constant");
        return solve<Op::exp>(constant(F(1)),F(0),F(1));
    }
    // Integer power on a unit; k=0 also works for nonunits. INT64_MIN is supported.
    Poly unit_power(std::int64_t k) const {
        if (!h||!w) return {};
        if (!k) return constant(F(1));
        const F u=inverse_of(c);
        const auto n=k<0?std::uint64_t(-(k+1))+1:std::uint64_t(k);
        return solve<Op::power>(constant(scalar_power(k<0?u:c,n)),F(k),u);
    }
    // Select the branch by supplying its constant coefficient. Not a general nonunit root test.
    std::optional<Poly> unit_root(std::uint64_t k,F root_constant) const {
        if (!k) throw std::invalid_argument("sparse bivariate FPS: zeroth root");
        if (!h||!w) return Poly{};
        const F u=inverse_of(c),a=inverse_of(F(k));
        if (!(scalar_power(root_constant,k)==c)) return std::nullopt;
        return solve<Op::power>(constant(root_constant),a,u);
    }
};

} // namespace eez::daily
