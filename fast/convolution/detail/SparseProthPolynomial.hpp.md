---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_convolution.cpp
    title: benchmarks/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_dense_outliers.cpp
    title: benchmarks/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_factored_origins.cpp
    title: benchmarks/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_fold_retention.cpp
    title: benchmarks/sparse_nonnegative_fold_retention.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_guaranteed.cpp
    title: benchmarks/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_interpolation.cpp
    title: benchmarks/sparse_nonnegative_interpolation.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_local_tiles.cpp
    title: benchmarks/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_mixed_radix.cpp
    title: benchmarks/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_oblique.cpp
    title: benchmarks/sparse_nonnegative_oblique.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_residue_ladders.cpp
    title: benchmarks/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_tile_profiles.cpp
    title: benchmarks/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: fast/convolution/SparseNonnegativeConvolution.hpp
    title: "\u975E\u8CA0\u6574\u6570\u4FC2\u6570\u306E\u758E\u306A\u7573\u307F\u8FBC\
      \u307F"
  - icon: ':warning:'
    path: fast/convolution/detail/SparseSupportLifting.hpp
    title: fast/convolution/detail/SparseSupportLifting.hpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_convolution.cpp
    title: tests/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_dense_outliers.cpp
    title: tests/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_factored_origins.cpp
    title: tests/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_fold_kernel.cpp
    title: tests/sparse_nonnegative_fold_kernel.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_guaranteed.cpp
    title: tests/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_interpolation_field.cpp
    title: tests/sparse_nonnegative_interpolation_field.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_lift_kernels.cpp
    title: tests/sparse_nonnegative_lift_kernels.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_local_tiles.cpp
    title: tests/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_mixed_radix.cpp
    title: tests/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_residue_ladders.cpp
    title: tests/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_retained_folds.cpp
    title: tests/sparse_nonnegative_retained_folds.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_strided_tiles.cpp
    title: tests/sparse_nonnegative_strided_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_tile_profiles.cpp
    title: tests/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_unit_pairs.cpp
    title: tests/sparse_nonnegative_unit_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseProthPolynomial.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/SparseProthPolynomial.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html\n\
    // Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.\n\
    // Coefficients of every polynomial are stored in ascending degree.\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n#include <type_traits>\n#if defined(__AVX2__)\n\
    #include <immintrin.h>\n#endif\n\nnamespace eez::fast::sparse_proth_detail {\n\
    using U128 = __uint128_t;\nstruct F {\n    static constexpr U128 P = (U128(25)\
    \ << 64) + 1;\n    U128 v{};\n    constexpr F(std::uint64_t x = 0) : v(x) {}\n\
    \    static constexpr F raw(U128 x) { F f; f.v = x; return f; }\n    // P = 25*2^64+1.\
    \ 3^((P-1)/2) = -1 (Proth certificate).\n    // Thus 3^25 has exact order 2^64,\
    \ including at the largest index.\n    static constexpr F root() { return F(847288609443ULL);\
    \ }\n    friend constexpr bool operator==(F, F) = default;\n    friend constexpr\
    \ F operator+(F a, F b) { U128 x=a.v+b.v; return raw(x>=P ? x-P : x); }\n    friend\
    \ constexpr F operator-(F a, F b) { return raw(a.v>=b.v ? a.v-b.v : a.v+P-b.v);\
    \ }\n    constexpr F operator-() const { return raw(v ? P-v : 0); }\n    friend\
    \ constexpr F operator*(F a, F b) {\n        using U64=std::uint64_t;\n      \
    \  const U64 al=U64(a.v), bl=U64(b.v), ah=U64(a.v>>64), bh=U64(b.v>>64);\n   \
    \     const U128 ll=U128(al)*bl;\n        // a*b = lo(ll)+2^64*h. Write h=25*q+r,\
    \ so h*2^64 = r*2^64-q mod P.\n        // h<626*2^64, q<P, and every intermediate\
    \ in this reduction fits U128.\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        const U128 q=h/25, r=h-25*q;\n        const U128 x=(r<<64)+U64(ll)+P-q;\n\
    \        return raw(x>=P ? x-P : x);\n    }\n    // Fixed-factor representation\
    \ b'=b/25 mod P. Then 25ab' equals b*a\n    // mod P, and the divisor in the last\
    \ reduction has only a 10-bit dividend.\n    constexpr F pre() const { return\
    \ *this * raw(P-(U128(1)<<64)); }\n    static constexpr F mul_pre(F a,F bs) {\n\
    \        using U64=std::uint64_t;\n        const U64 al=U64(a.v),bl=U64(bs.v),ah=U64(a.v>>64),bh=U64(bs.v>>64);\n\
    \        const U128 ll=U128(al)*bl;\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        // 25*(lo + 2^64*h) = 25*lo-h mod P; 0<=h<=625*2^64.\n        const U128\
    \ x=(26*P+25*U128(U64(ll)))-h;\n        const unsigned hi=unsigned(x>>64), q=hi/25;\n\
    \        const U128 r=(U128(hi-q*25)<<64)+U64(x);\n        return raw(r>=q ? r-q\
    \ : r+P-q);\n    }\n    constexpr F& operator+=(F b) { return *this=*this+b; }\n\
    \    constexpr F& operator-=(F b) { return *this=*this-b; }\n    constexpr F&\
    \ operator*=(F b) { return *this=*this*b; }\n    constexpr F pow(U128 n) const\
    \ {\n        F x=*this, y(1);\n        while(n) { if(n & 1) y*=x; n>>=1; if(n)\
    \ x*=x; }\n        return y;\n    }\n    static constexpr F stage_root(unsigned\
    \ lg) { return root().pow(U128(1)<<(64-lg)); }\n    constexpr F inv() const {\n\
    \        if(!v) throw std::domain_error(\"zero has no inverse\");\n        return\
    \ pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\nstatic_assert(F::root().pow(U128(1)<<63)\
    \ == -F(1));\n// Optional Goldilocks field for supports spanning less than its\
    \ multiplicative\n// order, with total positive mass below its characteristic.\
    \ The fixed 69-bit\n// field remains an unconditional full-uint64 fallback.\n\
    struct Word {\n    using U64=std::uint64_t;\n    static constexpr U64 eps=0xffffffffULL,\
    \ P=0xffffffff00000001ULL;\n    U64 v{};\n    constexpr Word(U64 x=0):v(x>=P?x-P:x){}\n\
    \    static constexpr Word raw(U64 x){Word a;a.v=x;return a;}\n    // 7 has order\
    \ 2^32*(3*5*17*257*65537) in this field.\n    static constexpr Word root(){return\
    \ Word(7);}\n    friend constexpr bool operator==(Word,Word)=default;\n    friend\
    \ constexpr Word operator+(Word a,Word b){\n        U64 s=a.v+b.v;\n        if(s<a.v)s+=eps;\n\
    \        return Word(s);\n    }\n    friend constexpr Word operator-(Word a,Word\
    \ b){\n        U64 s=a.v-b.v;\n        if(a.v<b.v)s-=eps;\n        return raw(s);\n\
    \    }\n    constexpr Word operator-()const{return raw(v?P-v:0);}\n    friend\
    \ constexpr Word operator*(Word a,Word b){\n        const U128 z=U128(a.v)*b.v;\n\
    \        const U64 l=U64(z), h=U64(z>>64);\n        const U64 u=h>>32, w=std::uint32_t(h)*eps;\n\
    \        // 2^64 = 2^32-1, 2^96=-1. Thus z = l-u+w (mod P).\n        U64 t=l-u;\
    \ if(l<u)t-=eps;\n        U64 r=t+w; if(r<t)r+=eps;\n        return Word(r);\n\
    \    }\n    constexpr Word& operator+=(Word b){return *this=*this+b;}\n    constexpr\
    \ Word& operator-=(Word b){return *this=*this-b;}\n    constexpr Word& operator*=(Word\
    \ b){return *this=*this*b;}\n    constexpr Word pre()const{return *this;}\n  \
    \  static constexpr Word mul_pre(Word a,Word b){return a*b;}\n    constexpr Word\
    \ pow(U64 k)const {\n        Word x=*this,y(1);\n        while(k){if(k&1)y*=x;k>>=1;if(k)x*=x;}\n\
    \        return y;\n    }\n    constexpr Word inv()const {\n        if(!v)throw\
    \ std::domain_error(\"zero has no inverse\");\n        return pow(P-2);\n    }\n\
    \    static constexpr Word stage_root(unsigned lg){\n        if(lg>32)throw std::length_error(\"\
    Goldilocks transform length\");\n        return root().pow((P-1)>>lg);\n    }\n\
    };\nstatic_assert(Word(7).pow(Word::P-1)==Word(1));\nstatic_assert([]{\n    for(std::uint64_t\
    \ q:{2u,3u,5u,17u,257u,65537u})\n        if(Word(7).pow((Word::P-1)/q)==Word(1))return\
    \ false;\n    return true;\n}());\n#if defined(__AVX2__)\nnamespace word_simd\
    \ {\n#if defined(__AVX512F__) && defined(__AVX512DQ__)\nusing V=__m512i; using\
    \ Mask=__mmask8;\ninline constexpr std::size_t lanes=8;\ninline V load(const Word*\
    \ p){return _mm512_loadu_si512(p);}\ninline void put(Word* p,V x){_mm512_storeu_si512(p,x);}\n\
    inline V fill(std::uint64_t x){return _mm512_set1_epi64(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm512_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm512_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm512_and_si512(x,y);}\n\
    inline V either(V x,V y){return _mm512_or_si512(x,y);}\ninline V shl32(V x){return\
    \ _mm512_maskz_slli_epi64(0xff,x,32);}\ninline V shr32(V x){return _mm512_maskz_srli_epi64(0xff,x,32);}\n\
    inline V prod32(V x,V y){return _mm512_maskz_mul_epu32(0xff,x,y);}\ninline Mask\
    \ less(V x,V y){return _mm512_cmplt_epu64_mask(x,y);}\ninline V incr(V x,Mask\
    \ m){return _mm512_mask_add_epi64(x,m,x,fill(Word::eps));}\ninline V decr(V x,Mask\
    \ m){return _mm512_mask_sub_epi64(x,m,x,fill(Word::eps));}\ninline Mask mor(Mask\
    \ x,Mask y){return Mask(x|y);}\n#else\nusing V=__m256i;using Mask=__m256i;\ninline\
    \ constexpr std::size_t lanes=4;\ninline V load(const Word* p){return _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i_u*>(p));}\ninline void put(Word* p,V x){_mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),x);}\n\
    inline V fill(std::uint64_t x){return _mm256_set1_epi64x(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm256_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm256_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm256_and_si256(x,y);}\n\
    inline V either(V x,V y){return _mm256_or_si256(x,y);}\ninline V shl32(V x){return\
    \ _mm256_slli_epi64(x,32);}\ninline V shr32(V x){return _mm256_srli_epi64(x,32);}\n\
    inline V prod32(V x,V y){return _mm256_mul_epu32(x,y);}\ninline Mask less(V x,V\
    \ y){const auto sign=fill(std::uint64_t(1)<<63);return _mm256_cmpgt_epi64(_mm256_xor_si256(y,sign),_mm256_xor_si256(x,sign));}\n\
    inline V incr(V x,Mask m){return plus(x,both(m,fill(Word::eps)));}\ninline V decr(V\
    \ x,Mask m){return minus(x,both(m,fill(Word::eps)));}\ninline Mask mor(Mask x,Mask\
    \ y){return either(x,y);}\n#endif\nstatic_assert(sizeof(Word)==sizeof(std::uint64_t));\n\
    inline V add(V x,V y) {\n    const V z=plus(x,y);\n    return incr(z,mor(less(z,x),less(fill(Word::P-1),z)));\n\
    }\ninline V sub(V x,V y) {return decr(minus(x,y),less(x,y));}\ninline V mul(V\
    \ a,V b) {\n    const V M=fill(Word::eps),a1=shr32(a),b1=shr32(b);\n    const\
    \ V ll=prod32(a,b),lh=prod32(a,b1),hl=prod32(a1,b),hh=prod32(a1,b1);\n    const\
    \ V mid=plus(shr32(ll),plus(both(lh,M),both(hl,M)));\n    const V lo=either(both(ll,M),shl32(mid));\n\
    \    const V hi=plus(plus(hh,shr32(mid)),plus(shr32(lh),shr32(hl)));\n    const\
    \ V u=shr32(hi),v=both(hi,M);\n    // Identical Goldilocks reduction to the scalar\
    \ operator*. After the\n    // borrow adjustment t<=2^64-1; (2^32-1)^2+t<2p, so\
    \ one carry-adjust suffices.\n    const V t=decr(minus(lo,u),less(lo,u));\n  \
    \  return add(t,minus(shl32(v),v));\n}\ninline const std::vector<Word>& inverse_roots(const\
    \ std::vector<Word>& r,std::size_t n){\n    static thread_local std::vector<Word>\
    \ back{Word(0),Word(1)};\n    if(back.size()<n){\n        const auto old=back.size();back.resize(n);\n\
    \        for(std::size_t m=old/2;m<n;m*=2){\n            back[m]=Word(1);\n  \
    \          for(std::size_t i=1;i<m;++i)back[m+i]=-r[2*m-i];\n        }\n    }\n\
    \    return back;\n}\ninline void long_stage(std::vector<Word>& a,const std::vector<Word>&\
    \ root,\n                       std::size_t m,bool inverse){\n    for(std::size_t\
    \ i=0;i<a.size();i+=2*m)for(std::size_t j=0;j<m;j+=lanes){\n        const V x=load(a.data()+i+j),y=load(a.data()+i+j+m),r=load(root.data()+m+j);\n\
    \        if(!inverse){\n            put(a.data()+i+j,add(x,y));put(a.data()+i+j+m,mul(sub(x,y),r));\n\
    \        }else{\n            const auto z=mul(y,r);put(a.data()+i+j,add(x,z));put(a.data()+i+j+m,sub(x,z));\n\
    \        }\n    }\n}\n} // namespace word_simd\n#endif\n\nusing Poly=std::vector<F>;\n\
    \n// Twiddles in the preconditioned representation. Forward DIF and inverse DIT\n\
    // share bit-reversed frequency ordering, so convolution needs no permutation.\n\
    template<class K>\ninline const std::vector<K>& ntt_roots(std::size_t n) {\n \
    \   using Poly=std::vector<K>;\n    static thread_local Poly roots{K(0),K(1).pre()};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size(); roots.resize(n);\n\
    \        for(std::size_t m=old;m<n;m*=2) {\n            const unsigned lg=unsigned(std::bit_width(m));\n\
    \            const K w=K::stage_root(lg).pre();\n            for(std::size_t j=m/2;j<m;++j)\
    \ {\n                roots[2*j]=roots[j]; roots[2*j+1]=K::mul_pre(roots[j],w);\n\
    \            }\n        }\n    }\n    return roots;\n}\ntemplate<class K>\ninline\
    \ void ntt_unordered(std::vector<K>& a, bool inverse) {\n    const std::size_t\
    \ n=a.size();\n    if(!std::has_single_bit(n)) throw std::invalid_argument(\"\
    expected a power of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots<K>(n);\n\
    \    if(!inverse) {\n        for(std::size_t m=n/2;m;m/=2) {\n#if defined(__AVX2__)\n\
    \            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n \
    \               word_simd::long_stage(a,r,m,false); continue;\n            }\n\
    #endif\n            for(std::size_t i=0;i<n;i+=2*m) {\n                const K\
    \ x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n                for(std::size_t\
    \ j=1;j<m;++j) {\n                    K x=a[i+j],y=a[i+j+m];a[i+j]=x+y;\n    \
    \                a[i+j+m]=K::mul_pre(x-y,r[m+j]);\n                }\n       \
    \     }\n        }\n    } else {\n        for(std::size_t m=1;m<n;m*=2) {\n#if\
    \ defined(__AVX2__)\n            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n\
    \                word_simd::long_stage(a,word_simd::inverse_roots(r,n),m,true);\
    \ continue;\n            }\n#endif\n            for(std::size_t i=0;i<n;i+=2*m)\
    \ {\n                const K x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n    \
    \            for(std::size_t j=1;j<m;++j) {\n                    // w^(-j) = -w^(m-j);\
    \ swap signs in butterflies instead.\n                    K x=a[i+j],y=K::mul_pre(a[i+j+m],r[2*m-j]);\n\
    \                    a[i+j]=x-y; a[i+j+m]=x+y;\n                }\n          \
    \  }\n        }\n        const K inv_n=K::raw(K::P-(K::P-1)/n).pre();\n      \
    \  for(K& x:a) x=K::mul_pre(x,inv_n);\n    }\n}\ntemplate<class K>\ninline void\
    \ ntt(std::vector<K>& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    const auto bitrev=[&] {\n        for(std::size_t i=1,j=0;i<n;++i)\
    \ {\n            std::size_t k=n/2; for(;j&k;k/=2)j^=k; j^=k;\n            if(i<j)std::swap(a[i],a[j]);\n\
    \        }\n    };\n    if(inverse) bitrev();\n    ntt_unordered(a,inverse);\n\
    \    if(!inverse) bitrev();\n}\ntemplate<class K>\ninline std::vector<K> mul(const\
    \ std::vector<K>& a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n\
    \    if(a.empty() || b.empty()) return {};\n    const std::size_t mx=a.max_size();\n\
    \    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"polynomial too long\"\
    );\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt_unordered(x,false);\
    \ ntt_unordered(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt_unordered(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ntemplate<class K>\ninline std::vector<K> inv_series(const std::vector<K>&\
    \ f, std::size_t n) {\n    using Poly=std::vector<K>;\n    if(!n) return {};\n\
    \    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse needs an\
    \ invertible constant\");\n    Poly g{f[0]==K(1)?K(1):f[0].inv()};\n    while(g.size()<n)\
    \ {\n        const auto m=std::min(n,2*g.size());\n        Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n\
    \        Poly err=mul(prefix,g); err.resize(m);\n        // Only the high half\
    \ of 2-f*g is needed; the low half is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n\
    \        Poly high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n\
    \        for(std::size_t i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return\
    \ g;\n}\n\n// a modulo a monic b; the returned vector has degree < deg(b) (not\
    \ trimmed).\ntemplate<class K>\ninline std::vector<K> rem(const std::vector<K>&\
    \ a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n    if(b.empty()\
    \ || b.back()!=K(1)) throw std::invalid_argument(\"expected a monic divisor\"\
    );\n    if(a.size()<b.size()) return a;\n    const std::size_t d=b.size()-1;\n\
    \    if(!d) return {};\n    const auto qn=a.size()-d;\n    if(d<=20 || qn<=20)\
    \ {\n        Poly r=a;\n        for(std::size_t i=r.size();i-- > d;) {\n     \
    \       const K q=r[i];\n            for(std::size_t j=0;j<d;++j) r[i-d+j]-=q*b[j];\n\
    \        }\n        r.resize(d); return r;\n    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n\
    \    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n    Poly q=mul(ar,inv_series(br,qn));\n\
    \    q.resize(qn); std::reverse(q.begin(),q.end());\n    Poly r=mul(q,b); r.resize(d);\n\
    \    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n    return r;\n}\n} // namespace\
    \ eez::fast::sparse_proth_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseProthPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html\n\
    // Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.\n\
    // Coefficients of every polynomial are stored in ascending degree.\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n#include <type_traits>\n#if defined(__AVX2__)\n\
    #include <immintrin.h>\n#endif\n\nnamespace eez::fast::sparse_proth_detail {\n\
    using U128 = __uint128_t;\nstruct F {\n    static constexpr U128 P = (U128(25)\
    \ << 64) + 1;\n    U128 v{};\n    constexpr F(std::uint64_t x = 0) : v(x) {}\n\
    \    static constexpr F raw(U128 x) { F f; f.v = x; return f; }\n    // P = 25*2^64+1.\
    \ 3^((P-1)/2) = -1 (Proth certificate).\n    // Thus 3^25 has exact order 2^64,\
    \ including at the largest index.\n    static constexpr F root() { return F(847288609443ULL);\
    \ }\n    friend constexpr bool operator==(F, F) = default;\n    friend constexpr\
    \ F operator+(F a, F b) { U128 x=a.v+b.v; return raw(x>=P ? x-P : x); }\n    friend\
    \ constexpr F operator-(F a, F b) { return raw(a.v>=b.v ? a.v-b.v : a.v+P-b.v);\
    \ }\n    constexpr F operator-() const { return raw(v ? P-v : 0); }\n    friend\
    \ constexpr F operator*(F a, F b) {\n        using U64=std::uint64_t;\n      \
    \  const U64 al=U64(a.v), bl=U64(b.v), ah=U64(a.v>>64), bh=U64(b.v>>64);\n   \
    \     const U128 ll=U128(al)*bl;\n        // a*b = lo(ll)+2^64*h. Write h=25*q+r,\
    \ so h*2^64 = r*2^64-q mod P.\n        // h<626*2^64, q<P, and every intermediate\
    \ in this reduction fits U128.\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        const U128 q=h/25, r=h-25*q;\n        const U128 x=(r<<64)+U64(ll)+P-q;\n\
    \        return raw(x>=P ? x-P : x);\n    }\n    // Fixed-factor representation\
    \ b'=b/25 mod P. Then 25ab' equals b*a\n    // mod P, and the divisor in the last\
    \ reduction has only a 10-bit dividend.\n    constexpr F pre() const { return\
    \ *this * raw(P-(U128(1)<<64)); }\n    static constexpr F mul_pre(F a,F bs) {\n\
    \        using U64=std::uint64_t;\n        const U64 al=U64(a.v),bl=U64(bs.v),ah=U64(a.v>>64),bh=U64(bs.v>>64);\n\
    \        const U128 ll=U128(al)*bl;\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        // 25*(lo + 2^64*h) = 25*lo-h mod P; 0<=h<=625*2^64.\n        const U128\
    \ x=(26*P+25*U128(U64(ll)))-h;\n        const unsigned hi=unsigned(x>>64), q=hi/25;\n\
    \        const U128 r=(U128(hi-q*25)<<64)+U64(x);\n        return raw(r>=q ? r-q\
    \ : r+P-q);\n    }\n    constexpr F& operator+=(F b) { return *this=*this+b; }\n\
    \    constexpr F& operator-=(F b) { return *this=*this-b; }\n    constexpr F&\
    \ operator*=(F b) { return *this=*this*b; }\n    constexpr F pow(U128 n) const\
    \ {\n        F x=*this, y(1);\n        while(n) { if(n & 1) y*=x; n>>=1; if(n)\
    \ x*=x; }\n        return y;\n    }\n    static constexpr F stage_root(unsigned\
    \ lg) { return root().pow(U128(1)<<(64-lg)); }\n    constexpr F inv() const {\n\
    \        if(!v) throw std::domain_error(\"zero has no inverse\");\n        return\
    \ pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\nstatic_assert(F::root().pow(U128(1)<<63)\
    \ == -F(1));\n// Optional Goldilocks field for supports spanning less than its\
    \ multiplicative\n// order, with total positive mass below its characteristic.\
    \ The fixed 69-bit\n// field remains an unconditional full-uint64 fallback.\n\
    struct Word {\n    using U64=std::uint64_t;\n    static constexpr U64 eps=0xffffffffULL,\
    \ P=0xffffffff00000001ULL;\n    U64 v{};\n    constexpr Word(U64 x=0):v(x>=P?x-P:x){}\n\
    \    static constexpr Word raw(U64 x){Word a;a.v=x;return a;}\n    // 7 has order\
    \ 2^32*(3*5*17*257*65537) in this field.\n    static constexpr Word root(){return\
    \ Word(7);}\n    friend constexpr bool operator==(Word,Word)=default;\n    friend\
    \ constexpr Word operator+(Word a,Word b){\n        U64 s=a.v+b.v;\n        if(s<a.v)s+=eps;\n\
    \        return Word(s);\n    }\n    friend constexpr Word operator-(Word a,Word\
    \ b){\n        U64 s=a.v-b.v;\n        if(a.v<b.v)s-=eps;\n        return raw(s);\n\
    \    }\n    constexpr Word operator-()const{return raw(v?P-v:0);}\n    friend\
    \ constexpr Word operator*(Word a,Word b){\n        const U128 z=U128(a.v)*b.v;\n\
    \        const U64 l=U64(z), h=U64(z>>64);\n        const U64 u=h>>32, w=std::uint32_t(h)*eps;\n\
    \        // 2^64 = 2^32-1, 2^96=-1. Thus z = l-u+w (mod P).\n        U64 t=l-u;\
    \ if(l<u)t-=eps;\n        U64 r=t+w; if(r<t)r+=eps;\n        return Word(r);\n\
    \    }\n    constexpr Word& operator+=(Word b){return *this=*this+b;}\n    constexpr\
    \ Word& operator-=(Word b){return *this=*this-b;}\n    constexpr Word& operator*=(Word\
    \ b){return *this=*this*b;}\n    constexpr Word pre()const{return *this;}\n  \
    \  static constexpr Word mul_pre(Word a,Word b){return a*b;}\n    constexpr Word\
    \ pow(U64 k)const {\n        Word x=*this,y(1);\n        while(k){if(k&1)y*=x;k>>=1;if(k)x*=x;}\n\
    \        return y;\n    }\n    constexpr Word inv()const {\n        if(!v)throw\
    \ std::domain_error(\"zero has no inverse\");\n        return pow(P-2);\n    }\n\
    \    static constexpr Word stage_root(unsigned lg){\n        if(lg>32)throw std::length_error(\"\
    Goldilocks transform length\");\n        return root().pow((P-1)>>lg);\n    }\n\
    };\nstatic_assert(Word(7).pow(Word::P-1)==Word(1));\nstatic_assert([]{\n    for(std::uint64_t\
    \ q:{2u,3u,5u,17u,257u,65537u})\n        if(Word(7).pow((Word::P-1)/q)==Word(1))return\
    \ false;\n    return true;\n}());\n#if defined(__AVX2__)\nnamespace word_simd\
    \ {\n#if defined(__AVX512F__) && defined(__AVX512DQ__)\nusing V=__m512i; using\
    \ Mask=__mmask8;\ninline constexpr std::size_t lanes=8;\ninline V load(const Word*\
    \ p){return _mm512_loadu_si512(p);}\ninline void put(Word* p,V x){_mm512_storeu_si512(p,x);}\n\
    inline V fill(std::uint64_t x){return _mm512_set1_epi64(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm512_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm512_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm512_and_si512(x,y);}\n\
    inline V either(V x,V y){return _mm512_or_si512(x,y);}\ninline V shl32(V x){return\
    \ _mm512_maskz_slli_epi64(0xff,x,32);}\ninline V shr32(V x){return _mm512_maskz_srli_epi64(0xff,x,32);}\n\
    inline V prod32(V x,V y){return _mm512_maskz_mul_epu32(0xff,x,y);}\ninline Mask\
    \ less(V x,V y){return _mm512_cmplt_epu64_mask(x,y);}\ninline V incr(V x,Mask\
    \ m){return _mm512_mask_add_epi64(x,m,x,fill(Word::eps));}\ninline V decr(V x,Mask\
    \ m){return _mm512_mask_sub_epi64(x,m,x,fill(Word::eps));}\ninline Mask mor(Mask\
    \ x,Mask y){return Mask(x|y);}\n#else\nusing V=__m256i;using Mask=__m256i;\ninline\
    \ constexpr std::size_t lanes=4;\ninline V load(const Word* p){return _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i_u*>(p));}\ninline void put(Word* p,V x){_mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),x);}\n\
    inline V fill(std::uint64_t x){return _mm256_set1_epi64x(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm256_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm256_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm256_and_si256(x,y);}\n\
    inline V either(V x,V y){return _mm256_or_si256(x,y);}\ninline V shl32(V x){return\
    \ _mm256_slli_epi64(x,32);}\ninline V shr32(V x){return _mm256_srli_epi64(x,32);}\n\
    inline V prod32(V x,V y){return _mm256_mul_epu32(x,y);}\ninline Mask less(V x,V\
    \ y){const auto sign=fill(std::uint64_t(1)<<63);return _mm256_cmpgt_epi64(_mm256_xor_si256(y,sign),_mm256_xor_si256(x,sign));}\n\
    inline V incr(V x,Mask m){return plus(x,both(m,fill(Word::eps)));}\ninline V decr(V\
    \ x,Mask m){return minus(x,both(m,fill(Word::eps)));}\ninline Mask mor(Mask x,Mask\
    \ y){return either(x,y);}\n#endif\nstatic_assert(sizeof(Word)==sizeof(std::uint64_t));\n\
    inline V add(V x,V y) {\n    const V z=plus(x,y);\n    return incr(z,mor(less(z,x),less(fill(Word::P-1),z)));\n\
    }\ninline V sub(V x,V y) {return decr(minus(x,y),less(x,y));}\ninline V mul(V\
    \ a,V b) {\n    const V M=fill(Word::eps),a1=shr32(a),b1=shr32(b);\n    const\
    \ V ll=prod32(a,b),lh=prod32(a,b1),hl=prod32(a1,b),hh=prod32(a1,b1);\n    const\
    \ V mid=plus(shr32(ll),plus(both(lh,M),both(hl,M)));\n    const V lo=either(both(ll,M),shl32(mid));\n\
    \    const V hi=plus(plus(hh,shr32(mid)),plus(shr32(lh),shr32(hl)));\n    const\
    \ V u=shr32(hi),v=both(hi,M);\n    // Identical Goldilocks reduction to the scalar\
    \ operator*. After the\n    // borrow adjustment t<=2^64-1; (2^32-1)^2+t<2p, so\
    \ one carry-adjust suffices.\n    const V t=decr(minus(lo,u),less(lo,u));\n  \
    \  return add(t,minus(shl32(v),v));\n}\ninline const std::vector<Word>& inverse_roots(const\
    \ std::vector<Word>& r,std::size_t n){\n    static thread_local std::vector<Word>\
    \ back{Word(0),Word(1)};\n    if(back.size()<n){\n        const auto old=back.size();back.resize(n);\n\
    \        for(std::size_t m=old/2;m<n;m*=2){\n            back[m]=Word(1);\n  \
    \          for(std::size_t i=1;i<m;++i)back[m+i]=-r[2*m-i];\n        }\n    }\n\
    \    return back;\n}\ninline void long_stage(std::vector<Word>& a,const std::vector<Word>&\
    \ root,\n                       std::size_t m,bool inverse){\n    for(std::size_t\
    \ i=0;i<a.size();i+=2*m)for(std::size_t j=0;j<m;j+=lanes){\n        const V x=load(a.data()+i+j),y=load(a.data()+i+j+m),r=load(root.data()+m+j);\n\
    \        if(!inverse){\n            put(a.data()+i+j,add(x,y));put(a.data()+i+j+m,mul(sub(x,y),r));\n\
    \        }else{\n            const auto z=mul(y,r);put(a.data()+i+j,add(x,z));put(a.data()+i+j+m,sub(x,z));\n\
    \        }\n    }\n}\n} // namespace word_simd\n#endif\n\nusing Poly=std::vector<F>;\n\
    \n// Twiddles in the preconditioned representation. Forward DIF and inverse DIT\n\
    // share bit-reversed frequency ordering, so convolution needs no permutation.\n\
    template<class K>\ninline const std::vector<K>& ntt_roots(std::size_t n) {\n \
    \   using Poly=std::vector<K>;\n    static thread_local Poly roots{K(0),K(1).pre()};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size(); roots.resize(n);\n\
    \        for(std::size_t m=old;m<n;m*=2) {\n            const unsigned lg=unsigned(std::bit_width(m));\n\
    \            const K w=K::stage_root(lg).pre();\n            for(std::size_t j=m/2;j<m;++j)\
    \ {\n                roots[2*j]=roots[j]; roots[2*j+1]=K::mul_pre(roots[j],w);\n\
    \            }\n        }\n    }\n    return roots;\n}\ntemplate<class K>\ninline\
    \ void ntt_unordered(std::vector<K>& a, bool inverse) {\n    const std::size_t\
    \ n=a.size();\n    if(!std::has_single_bit(n)) throw std::invalid_argument(\"\
    expected a power of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots<K>(n);\n\
    \    if(!inverse) {\n        for(std::size_t m=n/2;m;m/=2) {\n#if defined(__AVX2__)\n\
    \            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n \
    \               word_simd::long_stage(a,r,m,false); continue;\n            }\n\
    #endif\n            for(std::size_t i=0;i<n;i+=2*m) {\n                const K\
    \ x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n                for(std::size_t\
    \ j=1;j<m;++j) {\n                    K x=a[i+j],y=a[i+j+m];a[i+j]=x+y;\n    \
    \                a[i+j+m]=K::mul_pre(x-y,r[m+j]);\n                }\n       \
    \     }\n        }\n    } else {\n        for(std::size_t m=1;m<n;m*=2) {\n#if\
    \ defined(__AVX2__)\n            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n\
    \                word_simd::long_stage(a,word_simd::inverse_roots(r,n),m,true);\
    \ continue;\n            }\n#endif\n            for(std::size_t i=0;i<n;i+=2*m)\
    \ {\n                const K x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n    \
    \            for(std::size_t j=1;j<m;++j) {\n                    // w^(-j) = -w^(m-j);\
    \ swap signs in butterflies instead.\n                    K x=a[i+j],y=K::mul_pre(a[i+j+m],r[2*m-j]);\n\
    \                    a[i+j]=x-y; a[i+j+m]=x+y;\n                }\n          \
    \  }\n        }\n        const K inv_n=K::raw(K::P-(K::P-1)/n).pre();\n      \
    \  for(K& x:a) x=K::mul_pre(x,inv_n);\n    }\n}\ntemplate<class K>\ninline void\
    \ ntt(std::vector<K>& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    const auto bitrev=[&] {\n        for(std::size_t i=1,j=0;i<n;++i)\
    \ {\n            std::size_t k=n/2; for(;j&k;k/=2)j^=k; j^=k;\n            if(i<j)std::swap(a[i],a[j]);\n\
    \        }\n    };\n    if(inverse) bitrev();\n    ntt_unordered(a,inverse);\n\
    \    if(!inverse) bitrev();\n}\ntemplate<class K>\ninline std::vector<K> mul(const\
    \ std::vector<K>& a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n\
    \    if(a.empty() || b.empty()) return {};\n    const std::size_t mx=a.max_size();\n\
    \    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"polynomial too long\"\
    );\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt_unordered(x,false);\
    \ ntt_unordered(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt_unordered(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ntemplate<class K>\ninline std::vector<K> inv_series(const std::vector<K>&\
    \ f, std::size_t n) {\n    using Poly=std::vector<K>;\n    if(!n) return {};\n\
    \    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse needs an\
    \ invertible constant\");\n    Poly g{f[0]==K(1)?K(1):f[0].inv()};\n    while(g.size()<n)\
    \ {\n        const auto m=std::min(n,2*g.size());\n        Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n\
    \        Poly err=mul(prefix,g); err.resize(m);\n        // Only the high half\
    \ of 2-f*g is needed; the low half is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n\
    \        Poly high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n\
    \        for(std::size_t i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return\
    \ g;\n}\n\n// a modulo a monic b; the returned vector has degree < deg(b) (not\
    \ trimmed).\ntemplate<class K>\ninline std::vector<K> rem(const std::vector<K>&\
    \ a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n    if(b.empty()\
    \ || b.back()!=K(1)) throw std::invalid_argument(\"expected a monic divisor\"\
    );\n    if(a.size()<b.size()) return a;\n    const std::size_t d=b.size()-1;\n\
    \    if(!d) return {};\n    const auto qn=a.size()-d;\n    if(d<=20 || qn<=20)\
    \ {\n        Poly r=a;\n        for(std::size_t i=r.size();i-- > d;) {\n     \
    \       const K q=r[i];\n            for(std::size_t j=0;j<d;++j) r[i-d+j]-=q*b[j];\n\
    \        }\n        r.resize(d); return r;\n    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n\
    \    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n    Poly q=mul(ar,inv_series(br,qn));\n\
    \    q.resize(qn); std::reverse(q.begin(),q.end());\n    Poly r=mul(q,b); r.resize(d);\n\
    \    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n    return r;\n}\n} // namespace\
    \ eez::fast::sparse_proth_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/SparseProthPolynomial.hpp
  requiredBy:
  - fast/convolution/detail/SparseSupportLifting.hpp
  - fast/convolution/SparseNonnegativeConvolution.hpp
  - benchmarks/sparse_nonnegative_guaranteed.cpp
  - benchmarks/sparse_nonnegative_convolution.cpp
  - benchmarks/sparse_nonnegative_factored_origins.cpp
  - benchmarks/sparse_nonnegative_mixed_radix.cpp
  - benchmarks/sparse_nonnegative_local_tiles.cpp
  - benchmarks/sparse_nonnegative_oblique.cpp
  - benchmarks/sparse_nonnegative_fold_retention.cpp
  - benchmarks/sparse_nonnegative_residue_ladders.cpp
  - benchmarks/sparse_nonnegative_interpolation.cpp
  - benchmarks/sparse_nonnegative_tile_profiles.cpp
  - benchmarks/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_guaranteed.cpp
  - tests/sparse_nonnegative_convolution.cpp
  - tests/sparse_nonnegative_factored_origins.cpp
  - tests/sparse_nonnegative_unit_pairs.cpp
  - tests/sparse_nonnegative_mixed_radix.cpp
  - tests/sparse_nonnegative_local_tiles.cpp
  - tests/sparse_nonnegative_lift_kernels.cpp
  - tests/sparse_nonnegative_retained_folds.cpp
  - tests/sparse_nonnegative_residue_ladders.cpp
  - tests/sparse_nonnegative_fold_kernel.cpp
  - tests/sparse_nonnegative_interpolation_field.cpp
  - tests/sparse_nonnegative_tile_profiles.cpp
  - tests/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_strided_tiles.cpp
  timestamp: '2026-12-23 22:34:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/SparseProthPolynomial.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/SparseProthPolynomial.hpp
- /library/fast/convolution/detail/SparseProthPolynomial.hpp.html
title: fast/convolution/detail/SparseProthPolynomial.hpp
---
