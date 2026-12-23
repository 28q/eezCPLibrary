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
    path: benchmarks/sparse_nonnegative_local_tiles.cpp
    title: benchmarks/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_mixed_radix.cpp
    title: benchmarks/sparse_nonnegative_mixed_radix.cpp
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
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::fast::sparse_proth_detail {\n\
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
    \        return raw(x>=P ? x-P : x);\n    }\n    constexpr F& operator+=(F b)\
    \ { return *this=*this+b; }\n    constexpr F& operator-=(F b) { return *this=*this-b;\
    \ }\n    constexpr F& operator*=(F b) { return *this=*this*b; }\n    constexpr\
    \ F pow(U128 n) const {\n        F x=*this, y(1);\n        while(n) { if(n & 1)\
    \ y*=x; n>>=1; if(n) x*=x; }\n        return y;\n    }\n    constexpr F inv()\
    \ const {\n        if(!v) throw std::domain_error(\"zero has no inverse\");\n\
    \        return pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\n\
    static_assert(F::root().pow(U128(1)<<63) == -F(1));\nusing Poly=std::vector<F>;\n\
    \ninline const Poly& ntt_roots(std::size_t n) {\n    // Bit-reversal DIF/DIT twiddles,\
    \ shared within one thread. Cache grows only\n    // to the largest transform\
    \ length this thread has actually requested.\n    static thread_local Poly roots{F(0),F(1)};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size();\n     \
    \   roots.resize(n);\n        for(std::size_t m=old;m<n;m*=2) {\n            const\
    \ unsigned lg=unsigned(std::bit_width(m));\n            const F w=F::root().pow(U128(1)<<(64-lg));\n\
    \            for(std::size_t j=m/2;j<m;++j) {\n                roots[2*j]=roots[j];\
    \ roots[2*j+1]=roots[j]*w;\n            }\n        }\n    }\n    return roots;\n\
    }\n\ninline void ntt(Poly& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots(n);\n    if(inverse)\
    \ std::reverse(a.begin()+1,a.end());\n    for(std::size_t i=1,j=0;i<n;++i) {\n\
    \        std::size_t k=n/2;\n        for(;j&k;k/=2) j^=k;\n        j^=k;\n   \
    \     if(i<j) std::swap(a[i],a[j]);\n    }\n    for(std::size_t m=1;m<n;m*=2)\
    \ {\n        for(std::size_t i=0;i<n;i+=2*m)\n            for(std::size_t j=0;j<m;++j)\
    \ {\n                F x=a[i+j],y=a[i+j+m]*r[m+j];\n                a[i+j]=x+y;\
    \ a[i+j+m]=x-y;\n            }\n    }\n    if(inverse) {\n        const F inv_n=F::raw(F::P-(F::P-1)/n);\n\
    \        for(F& x:a) x*=inv_n;\n    }\n}\n\ninline Poly mul(const Poly& a, const\
    \ Poly& b) {\n    if(a.empty() || b.empty()) return {};\n    const std::size_t\
    \ mx=a.max_size();\n    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"\
    polynomial too long\");\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt(x,false);\
    \ ntt(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ninline Poly inv_series(const Poly& f, std::size_t n) {\n    if(!n)\
    \ return {};\n    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse\
    \ needs an invertible constant\");\n    Poly g{f[0]==F(1)?F(1):f[0].inv()};\n\
    \    while(g.size()<n) {\n        const auto m=std::min(n,2*g.size());\n     \
    \   Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n        Poly err=mul(prefix,g);\
    \ err.resize(m);\n        // Only the high half of 2-f*g is needed; the low half\
    \ is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n        Poly\
    \ high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n        for(std::size_t\
    \ i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return g;\n}\n\n// a modulo a\
    \ monic b; the returned vector has degree < deg(b) (not trimmed).\ninline Poly\
    \ rem(const Poly& a, const Poly& b) {\n    if(b.empty() || b.back()!=F(1)) throw\
    \ std::invalid_argument(\"expected a monic divisor\");\n    if(a.size()<b.size())\
    \ return a;\n    const std::size_t d=b.size()-1;\n    if(!d) return {};\n    const\
    \ auto qn=a.size()-d;\n    if(d<=20 || qn<=20) {\n        Poly r=a;\n        for(std::size_t\
    \ i=r.size();i-- > d;) {\n            const F q=r[i];\n            for(std::size_t\
    \ j=0;j<d;++j) r[i-d+j]-=q*b[j];\n        }\n        r.resize(d); return r;\n\
    \    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n\
    \    Poly q=mul(ar,inv_series(br,qn));\n    q.resize(qn); std::reverse(q.begin(),q.end());\n\
    \    Poly r=mul(q,b); r.resize(d);\n    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n\
    \    return r;\n}\n} // namespace eez::fast::sparse_proth_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseProthPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html\n\
    // Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.\n\
    // Coefficients of every polynomial are stored in ascending degree.\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::fast::sparse_proth_detail {\n\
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
    \        return raw(x>=P ? x-P : x);\n    }\n    constexpr F& operator+=(F b)\
    \ { return *this=*this+b; }\n    constexpr F& operator-=(F b) { return *this=*this-b;\
    \ }\n    constexpr F& operator*=(F b) { return *this=*this*b; }\n    constexpr\
    \ F pow(U128 n) const {\n        F x=*this, y(1);\n        while(n) { if(n & 1)\
    \ y*=x; n>>=1; if(n) x*=x; }\n        return y;\n    }\n    constexpr F inv()\
    \ const {\n        if(!v) throw std::domain_error(\"zero has no inverse\");\n\
    \        return pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\n\
    static_assert(F::root().pow(U128(1)<<63) == -F(1));\nusing Poly=std::vector<F>;\n\
    \ninline const Poly& ntt_roots(std::size_t n) {\n    // Bit-reversal DIF/DIT twiddles,\
    \ shared within one thread. Cache grows only\n    // to the largest transform\
    \ length this thread has actually requested.\n    static thread_local Poly roots{F(0),F(1)};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size();\n     \
    \   roots.resize(n);\n        for(std::size_t m=old;m<n;m*=2) {\n            const\
    \ unsigned lg=unsigned(std::bit_width(m));\n            const F w=F::root().pow(U128(1)<<(64-lg));\n\
    \            for(std::size_t j=m/2;j<m;++j) {\n                roots[2*j]=roots[j];\
    \ roots[2*j+1]=roots[j]*w;\n            }\n        }\n    }\n    return roots;\n\
    }\n\ninline void ntt(Poly& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots(n);\n    if(inverse)\
    \ std::reverse(a.begin()+1,a.end());\n    for(std::size_t i=1,j=0;i<n;++i) {\n\
    \        std::size_t k=n/2;\n        for(;j&k;k/=2) j^=k;\n        j^=k;\n   \
    \     if(i<j) std::swap(a[i],a[j]);\n    }\n    for(std::size_t m=1;m<n;m*=2)\
    \ {\n        for(std::size_t i=0;i<n;i+=2*m)\n            for(std::size_t j=0;j<m;++j)\
    \ {\n                F x=a[i+j],y=a[i+j+m]*r[m+j];\n                a[i+j]=x+y;\
    \ a[i+j+m]=x-y;\n            }\n    }\n    if(inverse) {\n        const F inv_n=F::raw(F::P-(F::P-1)/n);\n\
    \        for(F& x:a) x*=inv_n;\n    }\n}\n\ninline Poly mul(const Poly& a, const\
    \ Poly& b) {\n    if(a.empty() || b.empty()) return {};\n    const std::size_t\
    \ mx=a.max_size();\n    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"\
    polynomial too long\");\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt(x,false);\
    \ ntt(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ninline Poly inv_series(const Poly& f, std::size_t n) {\n    if(!n)\
    \ return {};\n    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse\
    \ needs an invertible constant\");\n    Poly g{f[0]==F(1)?F(1):f[0].inv()};\n\
    \    while(g.size()<n) {\n        const auto m=std::min(n,2*g.size());\n     \
    \   Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n        Poly err=mul(prefix,g);\
    \ err.resize(m);\n        // Only the high half of 2-f*g is needed; the low half\
    \ is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n        Poly\
    \ high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n        for(std::size_t\
    \ i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return g;\n}\n\n// a modulo a\
    \ monic b; the returned vector has degree < deg(b) (not trimmed).\ninline Poly\
    \ rem(const Poly& a, const Poly& b) {\n    if(b.empty() || b.back()!=F(1)) throw\
    \ std::invalid_argument(\"expected a monic divisor\");\n    if(a.size()<b.size())\
    \ return a;\n    const std::size_t d=b.size()-1;\n    if(!d) return {};\n    const\
    \ auto qn=a.size()-d;\n    if(d<=20 || qn<=20) {\n        Poly r=a;\n        for(std::size_t\
    \ i=r.size();i-- > d;) {\n            const F q=r[i];\n            for(std::size_t\
    \ j=0;j<d;++j) r[i-d+j]-=q*b[j];\n        }\n        r.resize(d); return r;\n\
    \    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n\
    \    Poly q=mul(ar,inv_series(br,qn));\n    q.resize(qn); std::reverse(q.begin(),q.end());\n\
    \    Poly r=mul(q,b); r.resize(d);\n    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n\
    \    return r;\n}\n} // namespace eez::fast::sparse_proth_detail\n"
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
  - benchmarks/sparse_nonnegative_fold_retention.cpp
  - benchmarks/sparse_nonnegative_residue_ladders.cpp
  - benchmarks/sparse_nonnegative_tile_profiles.cpp
  - benchmarks/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_guaranteed.cpp
  - tests/sparse_nonnegative_convolution.cpp
  - tests/sparse_nonnegative_factored_origins.cpp
  - tests/sparse_nonnegative_unit_pairs.cpp
  - tests/sparse_nonnegative_mixed_radix.cpp
  - tests/sparse_nonnegative_local_tiles.cpp
  - tests/sparse_nonnegative_retained_folds.cpp
  - tests/sparse_nonnegative_residue_ladders.cpp
  - tests/sparse_nonnegative_fold_kernel.cpp
  - tests/sparse_nonnegative_tile_profiles.cpp
  - tests/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_strided_tiles.cpp
  timestamp: '2026-12-23 21:10:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/SparseProthPolynomial.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/SparseProthPolynomial.hpp
- /library/fast/convolution/detail/SparseProthPolynomial.hpp.html
title: fast/convolution/detail/SparseProthPolynomial.hpp
---
