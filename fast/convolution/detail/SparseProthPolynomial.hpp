#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseProthPolynomial.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html
// Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.
// Coefficients of every polynomial are stored in ascending degree.
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::fast::sparse_proth_detail {
using U128 = __uint128_t;
struct F {
    static constexpr U128 P = (U128(25) << 64) + 1;
    U128 v{};
    constexpr F(std::uint64_t x = 0) : v(x) {}
    static constexpr F raw(U128 x) { F f; f.v = x; return f; }
    // P = 25*2^64+1. 3^((P-1)/2) = -1 (Proth certificate).
    // Thus 3^25 has exact order 2^64, including at the largest index.
    static constexpr F root() { return F(847288609443ULL); }
    friend constexpr bool operator==(F, F) = default;
    friend constexpr F operator+(F a, F b) { U128 x=a.v+b.v; return raw(x>=P ? x-P : x); }
    friend constexpr F operator-(F a, F b) { return raw(a.v>=b.v ? a.v-b.v : a.v+P-b.v); }
    constexpr F operator-() const { return raw(v ? P-v : 0); }
    friend constexpr F operator*(F a, F b) {
        using U64=std::uint64_t;
        const U64 al=U64(a.v), bl=U64(b.v), ah=U64(a.v>>64), bh=U64(b.v>>64);
        const U128 ll=U128(al)*bl;
        // a*b = lo(ll)+2^64*h. Write h=25*q+r, so h*2^64 = r*2^64-q mod P.
        // h<626*2^64, q<P, and every intermediate in this reduction fits U128.
        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);
        const U128 q=h/25, r=h-25*q;
        const U128 x=(r<<64)+U64(ll)+P-q;
        return raw(x>=P ? x-P : x);
    }
    constexpr F& operator+=(F b) { return *this=*this+b; }
    constexpr F& operator-=(F b) { return *this=*this-b; }
    constexpr F& operator*=(F b) { return *this=*this*b; }
    constexpr F pow(U128 n) const {
        F x=*this, y(1);
        while(n) { if(n & 1) y*=x; n>>=1; if(n) x*=x; }
        return y;
    }
    constexpr F inv() const {
        if(!v) throw std::domain_error("zero has no inverse");
        return pow(P-2);
    }
};
static_assert(F(3).pow((F::P-1)/2) == -F(1));
static_assert(F::root().pow(U128(1)<<63) == -F(1));
using Poly=std::vector<F>;

inline const Poly& ntt_roots(std::size_t n) {
    // Bit-reversal DIF/DIT twiddles, shared within one thread. Cache grows only
    // to the largest transform length this thread has actually requested.
    static thread_local Poly roots{F(0),F(1)};
    if(roots.size()<n) {
        const std::size_t old=roots.size();
        roots.resize(n);
        for(std::size_t m=old;m<n;m*=2) {
            const unsigned lg=unsigned(std::bit_width(m));
            const F w=F::root().pow(U128(1)<<(64-lg));
            for(std::size_t j=m/2;j<m;++j) {
                roots[2*j]=roots[j]; roots[2*j+1]=roots[j]*w;
            }
        }
    }
    return roots;
}

inline void ntt(Poly& a, bool inverse) {
    const std::size_t n=a.size();
    if(!std::has_single_bit(n)) throw std::invalid_argument("expected a power of two");
    if(n==1) return;
    const auto& r=ntt_roots(n);
    if(inverse) std::reverse(a.begin()+1,a.end());
    for(std::size_t i=1,j=0;i<n;++i) {
        std::size_t k=n/2;
        for(;j&k;k/=2) j^=k;
        j^=k;
        if(i<j) std::swap(a[i],a[j]);
    }
    for(std::size_t m=1;m<n;m*=2) {
        for(std::size_t i=0;i<n;i+=2*m)
            for(std::size_t j=0;j<m;++j) {
                F x=a[i+j],y=a[i+j+m]*r[m+j];
                a[i+j]=x+y; a[i+j+m]=x-y;
            }
    }
    if(inverse) {
        const F inv_n=F::raw(F::P-(F::P-1)/n);
        for(F& x:a) x*=inv_n;
    }
}

inline Poly mul(const Poly& a, const Poly& b) {
    if(a.empty() || b.empty()) return {};
    const std::size_t mx=a.max_size();
    if(a.size()>mx-(b.size()-1)) throw std::length_error("polynomial too long");
    const std::size_t k=a.size()+b.size()-1;
    if(std::min(a.size(),b.size())<=20) {
        Poly c(k);
        for(std::size_t i=0;i<a.size();++i)
            for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
        return c;
    }
    // vector<F>::max_size is well below the highest representable bit.
    const std::size_t n=std::bit_ceil(k);
    if(n>mx) throw std::length_error("transform too long");
    Poly x=a,y=b; x.resize(n); y.resize(n);
    ntt(x,false); ntt(y,false);
    for(std::size_t i=0;i<n;++i) x[i]*=y[i];
    ntt(x,true); x.resize(k); return x;
}

// Return the first n coefficients of 1/f. n=0 is allowed.
inline Poly inv_series(const Poly& f, std::size_t n) {
    if(!n) return {};
    if(f.empty() || !f[0].v) throw std::domain_error("series inverse needs an invertible constant");
    Poly g{f[0]==F(1)?F(1):f[0].inv()};
    while(g.size()<n) {
        const auto m=std::min(n,2*g.size());
        Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));
        Poly err=mul(prefix,g); err.resize(m);
        // Only the high half of 2-f*g is needed; the low half is exactly 1.
        Poly e(err.begin()+g.size(),err.end());
        Poly high=mul(g,e);
        const auto old=g.size(); g.resize(m);
        for(std::size_t i=old;i<m;++i) g[i]=-high[i-old];
    }
    return g;
}

// a modulo a monic b; the returned vector has degree < deg(b) (not trimmed).
inline Poly rem(const Poly& a, const Poly& b) {
    if(b.empty() || b.back()!=F(1)) throw std::invalid_argument("expected a monic divisor");
    if(a.size()<b.size()) return a;
    const std::size_t d=b.size()-1;
    if(!d) return {};
    const auto qn=a.size()-d;
    if(d<=20 || qn<=20) {
        Poly r=a;
        for(std::size_t i=r.size();i-- > d;) {
            const F q=r[i];
            for(std::size_t j=0;j<d;++j) r[i-d+j]-=q*b[j];
        }
        r.resize(d); return r;
    }
    Poly ar(a.rbegin(),a.rbegin()+qn);
    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));
    Poly q=mul(ar,inv_series(br,qn));
    q.resize(qn); std::reverse(q.begin(),q.end());
    Poly r=mul(q,b); r.resize(d);
    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];
    return r;
}
} // namespace eez::fast::sparse_proth_detail
