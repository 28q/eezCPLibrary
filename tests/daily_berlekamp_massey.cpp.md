---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/dp/BerlekampMassey.hpp
    title: "\u9010\u6B21 Berlekamp\u2013Massey\u30FB\u6700\u77ED\u7DDA\u5F62\u6F38\
      \u5316\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/BerlekampMassey.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BerlekampMassey.hpp.html\n\
    \n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The current coefficients fit precisely the prefix\
    \ seen so far.\ntemplate<class T>\nclass BerlekampMassey {\n    std::vector<T>\
    \ seen_;\n    std::vector<T> relation_{T(1)}, previous_{T(1)};\n    T inverse_discrepancy_\
    \ = T(1);\n    std::size_t ncoeff_ = 0, shift_ = 1;\n\npublic:\n    std::size_t\
    \ size() const { return seen_.size(); }\n    std::size_t order() const { return\
    \ ncoeff_; }\n\n    std::size_t push(T value) {\n        const auto i = size();\n\
    \        T discrepancy = value;\n        for (std::size_t j = 1; j <= ncoeff_;\
    \ ++j)\n            discrepancy = discrepancy + relation_[j] * seen_[i - j];\n\
    \        seen_.push_back(std::move(value));\n        if (discrepancy == T{}) {\n\
    \            ++shift_;\n            return order();\n        }\n        if (shift_\
    \ > relation_.max_size() - previous_.size())\n            throw std::length_error(\"\
    recurrence relation too large\");\n        const bool raises_order = ncoeff_ <=\
    \ i / 2;\n        std::vector<T> backup;\n        if (raises_order) backup = relation_;\n\
    \        if (relation_.size() < previous_.size() + shift_)\n            relation_.resize(previous_.size()\
    \ + shift_, T{});\n        const T scale = discrepancy * inverse_discrepancy_;\n\
    \        for (std::size_t j = 0; j < previous_.size(); ++j)\n            relation_[j\
    \ + shift_] = relation_[j + shift_] - previous_[j] * scale;\n        if (raises_order)\
    \ {\n            ncoeff_ = i + 1 - ncoeff_;\n            previous_ = std::move(backup);\n\
    \            if constexpr (requires { discrepancy.inv(); })\n                inverse_discrepancy_\
    \ = discrepancy.inv();\n            else inverse_discrepancy_ = T(1) / discrepancy;\n\
    \            shift_ = 1;\n        } else {\n            ++shift_;\n        }\n\
    \        return order();\n    }\n\n    // Oldest coefficient first: a[i] = sum(c[j]\
    \ * a[i-order()+j]).\n    std::vector<T> coefficients() const {\n        std::vector<T>\
    \ out;\n        out.reserve(ncoeff_);\n        for (std::size_t j = ncoeff_; j\
    \ > 0; --j) out.push_back(T{} - relation_[j]);\n        return out;\n    }\n};\n\
    \n}  // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#line 7 \"daily/convolution/ntt998.hpp\"\
    \n#include <cstdint>\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 3 \"tests/daily_berlekamp_massey.cpp\"\n\n#line\
    \ 5 \"tests/daily_berlekamp_massey.cpp\"\n#include <cassert>\n#line 8 \"tests/daily_berlekamp_massey.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_berlekamp_massey.cpp\"\n\nusing namespace\
    \ eez::daily;\nstruct Bit {\n    bool x=false;\n    Bit() = default;\n    Bit(int\
    \ v) : x(v&1) {}\n    friend Bit operator+(Bit a,Bit b) {return int(a.x!=b.x);}\n\
    \    friend Bit operator-(Bit a,Bit b) {return a+b;}\n    friend Bit operator*(Bit\
    \ a,Bit b) {return int(a.x && b.x);}\n    friend Bit operator/(Bit a,Bit b) {assert(b.x);return\
    \ a;}\n    friend bool operator==(Bit,Bit) = default;\n};\nstatic void exhaustive()\
    \ {\n    constexpr unsigned n=11;\n    for(unsigned bits=0;bits<(1U<<n);++bits)\
    \ {\n        BerlekampMassey<Bit> bm;\n        assert(bm.order()==0 && bm.coefficients().empty());\n\
    \        for(unsigned i=0;i<n;++i) {\n            const auto l=bm.push((bits>>i)&1U);\n\
    \            assert(l==bm.order() && bm.size()==i+1);\n            auto c=bm.coefficients();\n\
    \            assert(c.size()==l);\n            for(unsigned k=l;k<=i;++k) {\n\
    \                Bit x;\n                for(unsigned j=0;j<l;++j) x=x+c[j]*Bit((bits>>(k-l+j))&1U);\n\
    \                assert(x==Bit((bits>>k)&1U));\n            }\n            for(unsigned\
    \ d=0;d<l;++d) for(unsigned mask=0;mask<(1U<<d);++mask) {\n                bool\
    \ fits=true;\n                for(unsigned k=d;k<=i && fits;++k) {\n         \
    \           const unsigned xs=(bits>>(k-d))&mask;\n                    const bool\
    \ expected=std::popcount(xs)%2;\n                    fits=expected==bool((bits>>k)&1U);\n\
    \                }\n                assert(!fits);\n            }\n        }\n\
    \    }\n}\n\nstatic void random_recurrences() {\n    using M=ntt998::mint;\n \
    \   std::mt19937 rng(620);\n    for(int t=0;t<500;++t) {\n        const std::size_t\
    \ d=1+rng()%40;\n        std::vector<M> c(d),a(d);\n        for(auto& x:c) x=rng();\n\
    \        for(auto& x:a) x=rng();\n        if(t%4==0) c[0]=0;\n        for(std::size_t\
    \ i=d;i<4*d+1;++i) {\n            M u;\n            for(std::size_t j=0;j<d;++j)\
    \ u=u+c[j]*a[i-d+j];\n            a.push_back(u);\n        }\n        BerlekampMassey<M>\
    \ bm;\n        for(std::size_t i=0;i<2*d;++i) bm.push(a[i]);\n        const auto\
    \ guess=bm.coefficients();\n        const auto k=guess.size();\n        assert(k<=d);\n\
    \        for(std::size_t i=k;i<a.size();++i) {\n            M u;\n           \
    \ for(std::size_t j=0;j<k;++j) u=u+guess[j]*a[i-k+j];\n            assert(u==a[i]);\n\
    \        }\n    }\n    BerlekampMassey<M> late;\n    for(int i=0;i<200;++i) late.push(0);\n\
    \    assert(late.push(1)==201);\n    late.push(0);\n    assert(late.order()==201\
    \ && late.coefficients().back()==0);\n    for(int i=0;i<200;++i) late.push(0);\n\
    \    assert(late.order()==201 && late.coefficients().front()==0);\n}\n\nint main()\
    \ {\n    exhaustive();\n    random_recurrences();\n}\n"
  code: "#include \"../daily/dp/BerlekampMassey.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\nstruct Bit\
    \ {\n    bool x=false;\n    Bit() = default;\n    Bit(int v) : x(v&1) {}\n   \
    \ friend Bit operator+(Bit a,Bit b) {return int(a.x!=b.x);}\n    friend Bit operator-(Bit\
    \ a,Bit b) {return a+b;}\n    friend Bit operator*(Bit a,Bit b) {return int(a.x\
    \ && b.x);}\n    friend Bit operator/(Bit a,Bit b) {assert(b.x);return a;}\n \
    \   friend bool operator==(Bit,Bit) = default;\n};\nstatic void exhaustive() {\n\
    \    constexpr unsigned n=11;\n    for(unsigned bits=0;bits<(1U<<n);++bits) {\n\
    \        BerlekampMassey<Bit> bm;\n        assert(bm.order()==0 && bm.coefficients().empty());\n\
    \        for(unsigned i=0;i<n;++i) {\n            const auto l=bm.push((bits>>i)&1U);\n\
    \            assert(l==bm.order() && bm.size()==i+1);\n            auto c=bm.coefficients();\n\
    \            assert(c.size()==l);\n            for(unsigned k=l;k<=i;++k) {\n\
    \                Bit x;\n                for(unsigned j=0;j<l;++j) x=x+c[j]*Bit((bits>>(k-l+j))&1U);\n\
    \                assert(x==Bit((bits>>k)&1U));\n            }\n            for(unsigned\
    \ d=0;d<l;++d) for(unsigned mask=0;mask<(1U<<d);++mask) {\n                bool\
    \ fits=true;\n                for(unsigned k=d;k<=i && fits;++k) {\n         \
    \           const unsigned xs=(bits>>(k-d))&mask;\n                    const bool\
    \ expected=std::popcount(xs)%2;\n                    fits=expected==bool((bits>>k)&1U);\n\
    \                }\n                assert(!fits);\n            }\n        }\n\
    \    }\n}\n\nstatic void random_recurrences() {\n    using M=ntt998::mint;\n \
    \   std::mt19937 rng(620);\n    for(int t=0;t<500;++t) {\n        const std::size_t\
    \ d=1+rng()%40;\n        std::vector<M> c(d),a(d);\n        for(auto& x:c) x=rng();\n\
    \        for(auto& x:a) x=rng();\n        if(t%4==0) c[0]=0;\n        for(std::size_t\
    \ i=d;i<4*d+1;++i) {\n            M u;\n            for(std::size_t j=0;j<d;++j)\
    \ u=u+c[j]*a[i-d+j];\n            a.push_back(u);\n        }\n        BerlekampMassey<M>\
    \ bm;\n        for(std::size_t i=0;i<2*d;++i) bm.push(a[i]);\n        const auto\
    \ guess=bm.coefficients();\n        const auto k=guess.size();\n        assert(k<=d);\n\
    \        for(std::size_t i=k;i<a.size();++i) {\n            M u;\n           \
    \ for(std::size_t j=0;j<k;++j) u=u+guess[j]*a[i-k+j];\n            assert(u==a[i]);\n\
    \        }\n    }\n    BerlekampMassey<M> late;\n    for(int i=0;i<200;++i) late.push(0);\n\
    \    assert(late.push(1)==201);\n    late.push(0);\n    assert(late.order()==201\
    \ && late.coefficients().back()==0);\n    for(int i=0;i<200;++i) late.push(0);\n\
    \    assert(late.order()==201 && late.coefficients().front()==0);\n}\n\nint main()\
    \ {\n    exhaustive();\n    random_recurrences();\n}\n"
  dependsOn:
  - daily/dp/BerlekampMassey.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/daily_berlekamp_massey.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_berlekamp_massey.cpp
layout: document
redirect_from:
- /library/tests/daily_berlekamp_massey.cpp
- /library/tests/daily_berlekamp_massey.cpp.html
title: tests/daily_berlekamp_massey.cpp
---
