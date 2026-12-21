#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/CyclicSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/CyclicSeries.hpp.html
#include "GeometricPolynomial.hpp"
#include "PolynomialTools.hpp"

namespace eez::daily::fps998 {

// Coefficient i aggregates all exponents congruent to i mod n.
class CyclicSeries {
    usize n;
    bool spectral() const {
        return (ntt998::mod-1)%n==0 && (std::has_single_bit(n) || n<=(ntt998::max_size+2)/3);
    }
    template<bool inverse>
    Series transform(Series a) const {
        if (std::has_single_bit(n)) {
            ntt998::detail::transform<inverse>(a);
            return a;
        }
        // The non-binary DFT is evaluation on a geometric progression.
        auto r=mint(3).pow((ntt998::mod-1)/n);
        if (inverse) r=r.inv();
        Series b=geometric_evaluate<mint>(a,1,r,n,0,1,ntt998::convolution,
                                           [](mint t){ return std::optional{t.inv()}; });
        if (inverse) b/=mint(n);
        return b;
    }
    Series product(const Series& a,const Series& b) const {
        if (!std::has_single_bit(n) || n<=32) return fold(a*b);
        auto p=transform<false>(a);
        if (&a==&b) {
            for (auto& x:p) x*=x;
        } else {
            auto q=transform<false>(b);
            for (usize i=0; i<n; ++i) p[i]*=q[i];
        }
        return transform<true>(std::move(p));
    }
    template<bool sum>
    Series iterate(const Series& f,std::uint64_t k) const {
        if (!k) return sum ? Series(n) : Series{1}.pre(n);
        auto a=fold(f);
        if (spectral()) {
            a=transform<false>(std::move(a));
            for (auto& x:a) {
                if constexpr (sum) x=x==1 ? mint(k) : (x.pow(k)-1)*(x-1).inv();
                else x=x.pow(k);
            }
            return transform<true>(std::move(a));
        }
        Series r(n),s,block;
        r[0]=1;
        if constexpr (sum) { s.resize(n); block=r; }
        for (; k; k>>=1) {
            if (k&1) {
                if constexpr (sum) s+=product(r,block);
                r=product(r,a);
            }
            if (k>1) {
                if constexpr (sum) block+=product(a,block);
                a=product(a,a);
            }
        }
        if constexpr (sum) return s;
        return r;
    }
public:
    explicit CyclicSeries(usize period) : n(period) {
        if (!n) throw std::invalid_argument("zero period");
        if (n>ntt998::max_size/2 && n!=ntt998::max_size)
            throw std::length_error("cyclic convolution period");
    }
    Series fold(const Series& a) const {
        Series r(n);
        for (usize i=0; i<a.size(); i+=n) {
            const auto len=std::min(n,a.size()-i);
            for (usize j=0; j<len; ++j) r[j]+=a[i+j];
        }
        return r;
    }
    Series mul(const Series& a,const Series& b) const {
        auto x=fold(a);
        return &a==&b ? product(x,x) : product(x,fold(b));
    }
    Series correlate(const Series& a,const Series& b) const {
        auto x=fold(a);
        std::reverse(x.begin()+1,x.end());
        return product(x,fold(b));
    }
    Series pow(const Series& f,std::uint64_t k) const { return iterate<false>(f,k); }
    Series sum_powers(const Series& f,std::uint64_t k) const { return iterate<true>(f,k); }
    std::optional<Series> inv(const Series& f) const {
        auto a=fold(f);
        if (spectral()) {
            a=transform<false>(std::move(a));
            Series prefix(n+1,1);
            for (usize i=0; i<n; ++i) prefix[i+1]=prefix[i]*a[i];
            if (prefix[n]==0) return std::nullopt;
            auto z=prefix[n].inv();
            for (usize i=n; i--;) {
                auto v=z*a[i];
                a[i]=z*prefix[i];
                z=v;
            }
            return transform<true>(std::move(a));
        }
        Series m(n+1);
        m[0]=-1;
        m[n]=1;
        auto r=inv_mod(std::move(a),std::move(m));
        if (r) r->resize(n);
        return r;
    }
};
} // namespace eez::daily::fps998
