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
#include <type_traits>
#if defined(__AVX2__)
#include <immintrin.h>
#endif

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
    // Fixed-factor representation b'=b/25 mod P. Then 25ab' equals b*a
    // mod P, and the divisor in the last reduction has only a 10-bit dividend.
    constexpr F pre() const { return *this * raw(P-(U128(1)<<64)); }
    static constexpr F mul_pre(F a,F bs) {
        using U64=std::uint64_t;
        const U64 al=U64(a.v),bl=U64(bs.v),ah=U64(a.v>>64),bh=U64(bs.v>>64);
        const U128 ll=U128(al)*bl;
        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);
        // 25*(lo + 2^64*h) = 25*lo-h mod P; 0<=h<=625*2^64.
        const U128 x=(26*P+25*U128(U64(ll)))-h;
        const unsigned hi=unsigned(x>>64), q=hi/25;
        const U128 r=(U128(hi-q*25)<<64)+U64(x);
        return raw(r>=q ? r-q : r+P-q);
    }
    constexpr F& operator+=(F b) { return *this=*this+b; }
    constexpr F& operator-=(F b) { return *this=*this-b; }
    constexpr F& operator*=(F b) { return *this=*this*b; }
    constexpr F pow(U128 n) const {
        F x=*this, y(1);
        while(n) { if(n & 1) y*=x; n>>=1; if(n) x*=x; }
        return y;
    }
    static constexpr F stage_root(unsigned lg) { return root().pow(U128(1)<<(64-lg)); }
    constexpr F inv() const {
        if(!v) throw std::domain_error("zero has no inverse");
        return pow(P-2);
    }
};
static_assert(F(3).pow((F::P-1)/2) == -F(1));
static_assert(F::root().pow(U128(1)<<63) == -F(1));
// Optional Goldilocks field for supports spanning less than its multiplicative
// order, with total positive mass below its characteristic. The fixed 69-bit
// field remains an unconditional full-uint64 fallback.
struct Word {
    using U64=std::uint64_t;
    static constexpr U64 eps=0xffffffffULL, P=0xffffffff00000001ULL;
    U64 v{};
    constexpr Word(U64 x=0):v(x>=P?x-P:x){}
    static constexpr Word raw(U64 x){Word a;a.v=x;return a;}
    // 7 has order 2^32*(3*5*17*257*65537) in this field.
    static constexpr Word root(){return Word(7);}
    friend constexpr bool operator==(Word,Word)=default;
    friend constexpr Word operator+(Word a,Word b){
        U64 s=a.v+b.v;
        if(s<a.v)s+=eps;
        return Word(s);
    }
    friend constexpr Word operator-(Word a,Word b){
        U64 s=a.v-b.v;
        if(a.v<b.v)s-=eps;
        return raw(s);
    }
    constexpr Word operator-()const{return raw(v?P-v:0);}
    friend constexpr Word operator*(Word a,Word b){
        const U128 z=U128(a.v)*b.v;
        const U64 l=U64(z), h=U64(z>>64);
        const U64 u=h>>32, w=std::uint32_t(h)*eps;
        // 2^64 = 2^32-1, 2^96=-1. Thus z = l-u+w (mod P).
        U64 t=l-u; if(l<u)t-=eps;
        U64 r=t+w; if(r<t)r+=eps;
        return Word(r);
    }
    constexpr Word& operator+=(Word b){return *this=*this+b;}
    constexpr Word& operator-=(Word b){return *this=*this-b;}
    constexpr Word& operator*=(Word b){return *this=*this*b;}
    constexpr Word pre()const{return *this;}
    static constexpr Word mul_pre(Word a,Word b){return a*b;}
    constexpr Word pow(U64 k)const {
        Word x=*this,y(1);
        while(k){if(k&1)y*=x;k>>=1;if(k)x*=x;}
        return y;
    }
    constexpr Word inv()const {
        if(!v)throw std::domain_error("zero has no inverse");
        return pow(P-2);
    }
    static constexpr Word stage_root(unsigned lg){
        if(lg>32)throw std::length_error("Goldilocks transform length");
        return root().pow((P-1)>>lg);
    }
};
static_assert(Word(7).pow(Word::P-1)==Word(1));
static_assert([]{
    for(std::uint64_t q:{2u,3u,5u,17u,257u,65537u})
        if(Word(7).pow((Word::P-1)/q)==Word(1))return false;
    return true;
}());
#if defined(__AVX2__)
namespace word_simd {
#if defined(__AVX512F__) && defined(__AVX512DQ__)
using V=__m512i; using Mask=__mmask8;
inline constexpr std::size_t lanes=8;
inline V load(const Word* p){return _mm512_loadu_si512(p);}
inline void put(Word* p,V x){_mm512_storeu_si512(p,x);}
inline V fill(std::uint64_t x){return _mm512_set1_epi64(std::bit_cast<std::int64_t>(x));}
inline V plus(V x,V y){return _mm512_add_epi64(x,y);}
inline V minus(V x,V y){return _mm512_sub_epi64(x,y);}
inline V both(V x,V y){return _mm512_and_si512(x,y);}
inline V either(V x,V y){return _mm512_or_si512(x,y);}
inline V shl32(V x){return _mm512_maskz_slli_epi64(0xff,x,32);}
inline V shr32(V x){return _mm512_maskz_srli_epi64(0xff,x,32);}
inline V prod32(V x,V y){return _mm512_maskz_mul_epu32(0xff,x,y);}
inline Mask less(V x,V y){return _mm512_cmplt_epu64_mask(x,y);}
inline V incr(V x,Mask m){return _mm512_mask_add_epi64(x,m,x,fill(Word::eps));}
inline V decr(V x,Mask m){return _mm512_mask_sub_epi64(x,m,x,fill(Word::eps));}
inline Mask mor(Mask x,Mask y){return Mask(x|y);}
#else
using V=__m256i;using Mask=__m256i;
inline constexpr std::size_t lanes=4;
inline V load(const Word* p){return _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(p));}
inline void put(Word* p,V x){_mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),x);}
inline V fill(std::uint64_t x){return _mm256_set1_epi64x(std::bit_cast<std::int64_t>(x));}
inline V plus(V x,V y){return _mm256_add_epi64(x,y);}
inline V minus(V x,V y){return _mm256_sub_epi64(x,y);}
inline V both(V x,V y){return _mm256_and_si256(x,y);}
inline V either(V x,V y){return _mm256_or_si256(x,y);}
inline V shl32(V x){return _mm256_slli_epi64(x,32);}
inline V shr32(V x){return _mm256_srli_epi64(x,32);}
inline V prod32(V x,V y){return _mm256_mul_epu32(x,y);}
inline Mask less(V x,V y){const auto sign=fill(std::uint64_t(1)<<63);return _mm256_cmpgt_epi64(_mm256_xor_si256(y,sign),_mm256_xor_si256(x,sign));}
inline V incr(V x,Mask m){return plus(x,both(m,fill(Word::eps)));}
inline V decr(V x,Mask m){return minus(x,both(m,fill(Word::eps)));}
inline Mask mor(Mask x,Mask y){return either(x,y);}
#endif
static_assert(sizeof(Word)==sizeof(std::uint64_t));
inline V add(V x,V y) {
    const V z=plus(x,y);
    return incr(z,mor(less(z,x),less(fill(Word::P-1),z)));
}
inline V sub(V x,V y) {return decr(minus(x,y),less(x,y));}
inline V mul(V a,V b) {
    const V M=fill(Word::eps),a1=shr32(a),b1=shr32(b);
    const V ll=prod32(a,b),lh=prod32(a,b1),hl=prod32(a1,b),hh=prod32(a1,b1);
    const V mid=plus(shr32(ll),plus(both(lh,M),both(hl,M)));
    const V lo=either(both(ll,M),shl32(mid));
    const V hi=plus(plus(hh,shr32(mid)),plus(shr32(lh),shr32(hl)));
    const V u=shr32(hi),v=both(hi,M);
    // Identical Goldilocks reduction to the scalar operator*. After the
    // borrow adjustment t<=2^64-1; (2^32-1)^2+t<2p, so one carry-adjust suffices.
    const V t=decr(minus(lo,u),less(lo,u));
    return add(t,minus(shl32(v),v));
}
inline const std::vector<Word>& inverse_roots(const std::vector<Word>& r,std::size_t n){
    static thread_local std::vector<Word> back{Word(0),Word(1)};
    if(back.size()<n){
        const auto old=back.size();back.resize(n);
        for(std::size_t m=old/2;m<n;m*=2){
            back[m]=Word(1);
            for(std::size_t i=1;i<m;++i)back[m+i]=-r[2*m-i];
        }
    }
    return back;
}
inline void long_stage(std::vector<Word>& a,const std::vector<Word>& root,
                       std::size_t m,bool inverse){
    for(std::size_t i=0;i<a.size();i+=2*m)for(std::size_t j=0;j<m;j+=lanes){
        const V x=load(a.data()+i+j),y=load(a.data()+i+j+m),r=load(root.data()+m+j);
        if(!inverse){
            put(a.data()+i+j,add(x,y));put(a.data()+i+j+m,mul(sub(x,y),r));
        }else{
            const auto z=mul(y,r);put(a.data()+i+j,add(x,z));put(a.data()+i+j+m,sub(x,z));
        }
    }
}
} // namespace word_simd
#endif

using Poly=std::vector<F>;

// Twiddles in the preconditioned representation. Forward DIF and inverse DIT
// share bit-reversed frequency ordering, so convolution needs no permutation.
template<class K>
inline const std::vector<K>& ntt_roots(std::size_t n) {
    using Poly=std::vector<K>;
    static thread_local Poly roots{K(0),K(1).pre()};
    if(roots.size()<n) {
        const std::size_t old=roots.size(); roots.resize(n);
        for(std::size_t m=old;m<n;m*=2) {
            const unsigned lg=unsigned(std::bit_width(m));
            const K w=K::stage_root(lg).pre();
            for(std::size_t j=m/2;j<m;++j) {
                roots[2*j]=roots[j]; roots[2*j+1]=K::mul_pre(roots[j],w);
            }
        }
    }
    return roots;
}
template<class K>
inline void ntt_unordered(std::vector<K>& a, bool inverse) {
    const std::size_t n=a.size();
    if(!std::has_single_bit(n)) throw std::invalid_argument("expected a power of two");
    if(n==1) return;
    const auto& r=ntt_roots<K>(n);
    if(!inverse) {
        for(std::size_t m=n/2;m;m/=2) {
#if defined(__AVX2__)
            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){
                word_simd::long_stage(a,r,m,false); continue;
            }
#endif
            for(std::size_t i=0;i<n;i+=2*m) {
                const K x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;
                for(std::size_t j=1;j<m;++j) {
                    K x=a[i+j],y=a[i+j+m];a[i+j]=x+y;
                    a[i+j+m]=K::mul_pre(x-y,r[m+j]);
                }
            }
        }
    } else {
        for(std::size_t m=1;m<n;m*=2) {
#if defined(__AVX2__)
            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){
                word_simd::long_stage(a,word_simd::inverse_roots(r,n),m,true); continue;
            }
#endif
            for(std::size_t i=0;i<n;i+=2*m) {
                const K x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;
                for(std::size_t j=1;j<m;++j) {
                    // w^(-j) = -w^(m-j); swap signs in butterflies instead.
                    K x=a[i+j],y=K::mul_pre(a[i+j+m],r[2*m-j]);
                    a[i+j]=x-y; a[i+j+m]=x+y;
                }
            }
        }
        const K inv_n=K::raw(K::P-(K::P-1)/n).pre();
        for(K& x:a) x=K::mul_pre(x,inv_n);
    }
}
template<class K>
inline void ntt(std::vector<K>& a, bool inverse) {
    const std::size_t n=a.size();
    if(!std::has_single_bit(n)) throw std::invalid_argument("expected a power of two");
    const auto bitrev=[&] {
        for(std::size_t i=1,j=0;i<n;++i) {
            std::size_t k=n/2; for(;j&k;k/=2)j^=k; j^=k;
            if(i<j)std::swap(a[i],a[j]);
        }
    };
    if(inverse) bitrev();
    ntt_unordered(a,inverse);
    if(!inverse) bitrev();
}
template<class K>
inline std::vector<K> mul(const std::vector<K>& a, const std::vector<K>& b) {
    using Poly=std::vector<K>;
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
    ntt_unordered(x,false); ntt_unordered(y,false);
    for(std::size_t i=0;i<n;++i) x[i]*=y[i];
    ntt_unordered(x,true); x.resize(k); return x;
}

// Return the first n coefficients of 1/f. n=0 is allowed.
template<class K>
inline std::vector<K> inv_series(const std::vector<K>& f, std::size_t n) {
    using Poly=std::vector<K>;
    if(!n) return {};
    if(f.empty() || !f[0].v) throw std::domain_error("series inverse needs an invertible constant");
    Poly g{f[0]==K(1)?K(1):f[0].inv()};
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
template<class K>
inline std::vector<K> rem(const std::vector<K>& a, const std::vector<K>& b) {
    using Poly=std::vector<K>;
    if(b.empty() || b.back()!=K(1)) throw std::invalid_argument("expected a monic divisor");
    if(a.size()<b.size()) return a;
    const std::size_t d=b.size()-1;
    if(!d) return {};
    const auto qn=a.size()-d;
    if(d<=20 || qn<=20) {
        Poly r=a;
        for(std::size_t i=r.size();i-- > d;) {
            const K q=r[i];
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
