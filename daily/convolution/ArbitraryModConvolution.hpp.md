---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/ModFPS.hpp
    title: "\u4EFB\u610F\u306E 32 \u30D3\u30C3\u30C8\u56FA\u5B9A\u6CD5\u3067\u306E\
      \u5F62\u5F0F\u7684\u51AA\u7D1A\u6570"
  - icon: ':warning:'
    path: fast/math/HarmonicNumber.hpp
    title: "\u7D20\u6570 mod \u3067\u306E\u8ABF\u548C\u6570\u3068\u533A\u9593\u9006\
      \u6570\u548C"
  - icon: ':warning:'
    path: tests/daily_fps_shortcuts.cpp
    title: tests/daily_fps_shortcuts.cpp
  - icon: ':warning:'
    path: tests/daily_mod_fps.cpp
    title: tests/daily_mod_fps.cpp
  - icon: ':warning:'
    path: tests/harmonic_number.cpp
    title: tests/harmonic_number.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/ArbitraryModConvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ArbitraryModConvolution.hpp
  bundledCode: "#line 2 \"daily/convolution/ArbitraryModConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ArbitraryModConvolution.hpp.html\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n\
    #line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n#include <ostream>\n#line\
    \ 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily {\n\ntemplate<std::uint32_t\
    \ P>\nclass ModInt {\n    static_assert(P >= 2);\n    std::uint32_t v_ = 0;\n\n\
    public:\n    constexpr ModInt() = default;\n    template<std::integral I>\n  \
    \  constexpr ModInt(I x) {\n        if constexpr (std::signed_integral<I>) {\n\
    \            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);\n\
    \            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);\n        } else\
    \ {\n            v_ = static_cast<std::uint64_t>(x) % P;\n        }\n    }\n \
    \   static constexpr std::uint32_t modulus() { return P; }\n    constexpr std::uint32_t\
    \ value() const { return v_; }\n    constexpr ModInt& operator+=(ModInt b) {\n\
    \        const auto s = std::uint64_t(v_) + b.v_;\n        v_ = static_cast<std::uint32_t>(s\
    \ < P ? s : s - P);\n        return *this;\n    }\n    constexpr ModInt& operator-=(ModInt\
    \ b) {\n        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);\n        return\
    \ *this;\n    }\n    constexpr ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"daily/convolution/ArbitraryModConvolution.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#line 8 \"daily/convolution/ArbitraryModConvolution.hpp\"\
    \n#include <span>\n#line 10 \"daily/convolution/ArbitraryModConvolution.hpp\"\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace arbitrary_conv_detail {\n\
    using U=std::uint32_t;\nusing W=std::uint64_t;\nusing Size=std::size_t;\ninline\
    \ constexpr U p=998244353,q=469762049,r=167772161;\ninline constexpr Size max_length=Size(1)<<23;\n\
    inline constexpr W pq=W(p)*q;\n\n// All three primes admit 2^23-th roots generated\
    \ by 3. Forward uses DIF\n// and inverse uses DIT, so the bit-reversed order never\
    \ needs a permutation.\ntemplate<U P,bool inverse>\nvoid transform(std::vector<ModInt<P>>&\
    \ a) {\n    using F=ModInt<P>;\n    const Size n=a.size();\n    for (Size len=inverse\
    \ ? 2 : n; len>=2 && len<=n; len=inverse ? len*2 : len/2) {\n        const Size\
    \ h=len/2;\n        const F step=F(3).pow(inverse ? P-1-(P-1)/len : (P-1)/len);\n\
    \        for (Size i=0; i<n; i+=len) {\n            F w=1;\n            for (Size\
    \ j=i; j<i+h; ++j,w*=step) {\n                F u=a[j],v=a[j+h];\n           \
    \     if constexpr (inverse) {\n                    v*=w;\n                  \
    \  a[j]=u+v;\n                    a[j+h]=u-v;\n                } else {\n    \
    \                a[j]=u+v;\n                    a[j+h]=(u-v)*w;\n            \
    \    }\n            }\n        }\n    }\n    if constexpr (inverse) {\n      \
    \  F scale=F(n).inv();\n        for (auto& x:a) x*=scale;\n    }\n}\n\ntemplate<U\
    \ P,U M>\nstd::vector<ModInt<P>> convolution(std::span<const ModInt<M>> a,std::span<const\
    \ ModInt<M>> b) {\n    const Size len=a.size()+b.size()-1,n=std::bit_ceil(len);\n\
    \    auto convert=[n](auto s) {\n        std::vector<ModInt<P>> x(n);\n      \
    \  for (Size i=0; i<s.size(); ++i) x[i]=s[i].value();\n        transform<P,false>(x);\n\
    \        return x;\n    };\n    auto x=convert(a);\n    if (a.data()==b.data()\
    \ && a.size()==b.size()) {\n        for (auto& v:x) v*=v;\n    } else {\n    \
    \    auto y=convert(b);\n        for (Size i=0; i<n; ++i) x[i]*=y[i];\n    }\n\
    \    transform<P,true>(x);\n    x.resize(len);\n    return x;\n}\n} // namespace\
    \ arbitrary_conv_detail\n\n// Exact ordinary convolution modulo any fixed 32-bit\
    \ modulus >= 2.\n// At most 2^22 products contribute to each coefficient. Even\
    \ the largest\n// canonical representatives fit below p*q*r when multiplied and\
    \ summed.\ntemplate<std::uint32_t M>\nstd::vector<ModInt<M>> convolution_any_mod(std::span<const\
    \ ModInt<M>> a,\n                                           std::span<const ModInt<M>>\
    \ b) {\n    using namespace arbitrary_conv_detail;\n    using F=ModInt<M>;\n \
    \   if (a.empty() || b.empty()) return {};\n    if (a.size()>max_length || b.size()>max_length-a.size()+1)\n\
    \        throw std::length_error(\"convolution length exceeds 2^23\");\n    const\
    \ Size n=a.size()+b.size()-1;\n    if (std::min(a.size(),b.size())<=32) {\n  \
    \      std::vector<F> out(n);\n        if (a.size()>b.size()) std::swap(a,b);\n\
    \        for (Size i=0; i<a.size(); ++i)\n            for (Size j=0; j<b.size();\
    \ ++j) out[i+j]+=a[i]*b[j];\n        return out;\n    }\n    if constexpr (M==p\
    \ || M==q || M==r) return convolution<M>(a,b);\n    else {\n        static_assert(W(UINT32_MAX)*UINT32_MAX/pq\
    \ < r/(max_length/2));\n        const auto x=convolution<p>(a,b);\n        const\
    \ auto y=convolution<q>(a,b);\n        const auto z=convolution<r>(a,b);\n   \
    \     constexpr auto inv_p=ModInt<q>(p).pow(q-2);\n        constexpr auto inv_pq=ModInt<r>(pq).pow(r-2);\n\
    \        std::vector<F> out(n);\n        for (Size i=0; i<n; ++i) {\n        \
    \    auto t=(y[i]-ModInt<q>(x[i].value()))*inv_p;\n            const W low=x[i].value()+W(p)*t.value();\n\
    \            auto high=(z[i]-ModInt<r>(low))*inv_pq;\n            out[i]=F(low)+F(pq)*F(high.value());\n\
    \        }\n        return out;\n    }\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ArbitraryModConvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/ArbitraryModConvolution.hpp.html\n\
    #include \"../math/ModInt.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nnamespace arbitrary_conv_detail {\nusing\
    \ U=std::uint32_t;\nusing W=std::uint64_t;\nusing Size=std::size_t;\ninline constexpr\
    \ U p=998244353,q=469762049,r=167772161;\ninline constexpr Size max_length=Size(1)<<23;\n\
    inline constexpr W pq=W(p)*q;\n\n// All three primes admit 2^23-th roots generated\
    \ by 3. Forward uses DIF\n// and inverse uses DIT, so the bit-reversed order never\
    \ needs a permutation.\ntemplate<U P,bool inverse>\nvoid transform(std::vector<ModInt<P>>&\
    \ a) {\n    using F=ModInt<P>;\n    const Size n=a.size();\n    for (Size len=inverse\
    \ ? 2 : n; len>=2 && len<=n; len=inverse ? len*2 : len/2) {\n        const Size\
    \ h=len/2;\n        const F step=F(3).pow(inverse ? P-1-(P-1)/len : (P-1)/len);\n\
    \        for (Size i=0; i<n; i+=len) {\n            F w=1;\n            for (Size\
    \ j=i; j<i+h; ++j,w*=step) {\n                F u=a[j],v=a[j+h];\n           \
    \     if constexpr (inverse) {\n                    v*=w;\n                  \
    \  a[j]=u+v;\n                    a[j+h]=u-v;\n                } else {\n    \
    \                a[j]=u+v;\n                    a[j+h]=(u-v)*w;\n            \
    \    }\n            }\n        }\n    }\n    if constexpr (inverse) {\n      \
    \  F scale=F(n).inv();\n        for (auto& x:a) x*=scale;\n    }\n}\n\ntemplate<U\
    \ P,U M>\nstd::vector<ModInt<P>> convolution(std::span<const ModInt<M>> a,std::span<const\
    \ ModInt<M>> b) {\n    const Size len=a.size()+b.size()-1,n=std::bit_ceil(len);\n\
    \    auto convert=[n](auto s) {\n        std::vector<ModInt<P>> x(n);\n      \
    \  for (Size i=0; i<s.size(); ++i) x[i]=s[i].value();\n        transform<P,false>(x);\n\
    \        return x;\n    };\n    auto x=convert(a);\n    if (a.data()==b.data()\
    \ && a.size()==b.size()) {\n        for (auto& v:x) v*=v;\n    } else {\n    \
    \    auto y=convert(b);\n        for (Size i=0; i<n; ++i) x[i]*=y[i];\n    }\n\
    \    transform<P,true>(x);\n    x.resize(len);\n    return x;\n}\n} // namespace\
    \ arbitrary_conv_detail\n\n// Exact ordinary convolution modulo any fixed 32-bit\
    \ modulus >= 2.\n// At most 2^22 products contribute to each coefficient. Even\
    \ the largest\n// canonical representatives fit below p*q*r when multiplied and\
    \ summed.\ntemplate<std::uint32_t M>\nstd::vector<ModInt<M>> convolution_any_mod(std::span<const\
    \ ModInt<M>> a,\n                                           std::span<const ModInt<M>>\
    \ b) {\n    using namespace arbitrary_conv_detail;\n    using F=ModInt<M>;\n \
    \   if (a.empty() || b.empty()) return {};\n    if (a.size()>max_length || b.size()>max_length-a.size()+1)\n\
    \        throw std::length_error(\"convolution length exceeds 2^23\");\n    const\
    \ Size n=a.size()+b.size()-1;\n    if (std::min(a.size(),b.size())<=32) {\n  \
    \      std::vector<F> out(n);\n        if (a.size()>b.size()) std::swap(a,b);\n\
    \        for (Size i=0; i<a.size(); ++i)\n            for (Size j=0; j<b.size();\
    \ ++j) out[i+j]+=a[i]*b[j];\n        return out;\n    }\n    if constexpr (M==p\
    \ || M==q || M==r) return convolution<M>(a,b);\n    else {\n        static_assert(W(UINT32_MAX)*UINT32_MAX/pq\
    \ < r/(max_length/2));\n        const auto x=convolution<p>(a,b);\n        const\
    \ auto y=convolution<q>(a,b);\n        const auto z=convolution<r>(a,b);\n   \
    \     constexpr auto inv_p=ModInt<q>(p).pow(q-2);\n        constexpr auto inv_pq=ModInt<r>(pq).pow(r-2);\n\
    \        std::vector<F> out(n);\n        for (Size i=0; i<n; ++i) {\n        \
    \    auto t=(y[i]-ModInt<q>(x[i].value()))*inv_p;\n            const W low=x[i].value()+W(p)*t.value();\n\
    \            auto high=(z[i]-ModInt<r>(low))*inv_pq;\n            out[i]=F(low)+F(pq)*F(high.value());\n\
    \        }\n        return out;\n    }\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/convolution/ArbitraryModConvolution.hpp
  requiredBy:
  - fast/math/HarmonicNumber.hpp
  - daily/fps/ModFPS.hpp
  - tests/daily_fps_shortcuts.cpp
  - tests/daily_mod_fps.cpp
  - tests/harmonic_number.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/ArbitraryModConvolution.hpp
layout: document
title: "\u4EFB\u610F\u306E 32 \u30D3\u30C3\u30C8\u56FA\u5B9A\u6CD5\u306E\u7573\u307F\
  \u8FBC\u307F"
---

## 問題

整数列 a, b が与えられる。各 k について $\\sum_{i+j=k} a_i b_j$ を指定した法で求める。法は素数・合成数のどちらでもよい。

## API

`eez::daily::convolution_any_mod<M>(a,b)`。入力は `ModInt<M>` の span 2 本で、vector をそのまま渡せる。M は 2 以上 $2^{32}-1$ 以下のコンパイル時定数。
片方が空なら空列。両方非空なら末尾の零を含む全長の vector を返す。
出力長の上限は $2^{23}$。

## 計算量

出力長を L として $O(L\\log L)$ 時間、$O(L)$ 追加領域。
短い側の長さが 32 以下なら直接積。法が 998244353、469762049、167772161 のいずれかならその法で NTT を行う。その他はこの 3 法の剰余を使う。
各係数に寄与する項数は最大 $2^{22}$ で、標準代表元で積和を計算しても 3 法の積より小さい。復元時は最初の 2 法の積までを 64 ビットで保持し、最上位の寄与を指定法で加える。

## 使用例

~~~cpp
#include "daily/convolution/ArbitraryModConvolution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using V=std::vector<ModInt<12>>;
    V a{1,7}, b{3,2};
    assert(convolution_any_mod<12>(a,b)==V({3,11,2}));
}
~~~
