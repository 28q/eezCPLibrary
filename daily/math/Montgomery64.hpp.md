---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_montgomery64.cpp
    title: tests/daily_montgomery64.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/Montgomery64.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/Montgomery64.hpp
  bundledCode: "#line 2 \"daily/math/Montgomery64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Montgomery64.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nclass Montgomery64 {\n    using U=std::uint64_t;\n    struct Wide { U hi,lo;\
    \ };\n    U m_,neg_inverse_=1,radix2_=0,one_=0;\n\n    static constexpr Wide wide_product(U\
    \ x,U y) noexcept {\n        const U x0=static_cast<std::uint32_t>(x),y0=static_cast<std::uint32_t>(y);\n\
    \        const U z=x0*y0,t=(x>>32)*y0+(z>>32);\n        const U s=x0*(y>>32)+static_cast<std::uint32_t>(t);\n\
    \        return {(x>>32)*(y>>32)+(t>>32)+(s>>32),(s<<32)|static_cast<std::uint32_t>(z)};\n\
    \    }\n\n    constexpr U reduce(Wide x) const noexcept {\n        const auto\
    \ offset=wide_product(x.lo*neg_inverse_,m_);\n        const bool carry=x.lo+offset.lo<x.lo;\n\
    \        const U hi=x.hi+offset.hi;\n        const U raw=hi+carry;\n        //\
    \ The quotient of (x + offset) by 2^64 can be 65 bits for large m.\n        const\
    \ bool overflow=hi<x.hi||raw<hi;\n        return overflow||raw>=m_?raw-m_:raw;\n\
    \    }\n\n    constexpr U add_raw(U a,U b) const noexcept { return a>=m_-b?a-(m_-b):a+b;\
    \ }\n\npublic:\n    class Residue {\n        U data_=0;\n        explicit constexpr\
    \ Residue(U x):data_(x) {}\n        friend class Montgomery64;\n    public:\n\
    \        constexpr Residue()=default;\n        friend constexpr bool operator==(Residue,Residue)=default;\n\
    \    };\n\n    explicit constexpr Montgomery64(U modulus):m_(modulus) {\n    \
    \    if (!(m_&1)) throw std::invalid_argument(\"Montgomery modulus must be positive\
    \ and odd\");\n        U inverse=1;\n        for (unsigned i=0;i<6;++i) inverse*=2-m_*inverse;\n\
    \        neg_inverse_=U{0}-inverse;\n        one_=(U{0}-m_)%m_;\n        radix2_=one_;\n\
    \        for (unsigned i=0;i<64;++i) radix2_=add_raw(radix2_,radix2_);\n    }\n\
    \n    constexpr U modulus() const noexcept { return m_; }\n    constexpr Residue\
    \ one() const noexcept { return Residue(one_); }\n\n    // Only combine residues\
    \ made for the same modulus.\n    constexpr Residue encode(U x) const noexcept\
    \ { return Residue(reduce(wide_product(x%m_,radix2_))); }\n    constexpr Residue\
    \ encode_signed(std::int64_t x) const noexcept {\n        const auto u=static_cast<U>(x);\n\
    \        if (x>=0) return encode(u);\n        const auto v=(U{0}-u)%m_;\n    \
    \    return encode(v?m_-v:0);\n    }\n    constexpr U decode(Residue x) const\
    \ noexcept { return reduce({0,x.data_}); }\n\n    constexpr Residue add(Residue\
    \ a,Residue b) const noexcept {\n        return Residue(add_raw(a.data_,b.data_));\n\
    \    }\n    constexpr Residue subtract(Residue a,Residue b) const noexcept {\n\
    \        return Residue(a.data_>=b.data_?a.data_-b.data_:m_-(b.data_-a.data_));\n\
    \    }\n    constexpr Residue multiply(Residue a,Residue b) const noexcept {\n\
    \        return Residue(reduce(wide_product(a.data_,b.data_)));\n    }\n\n   \
    \ constexpr Residue power(Residue a,U exponent) const noexcept {\n        auto\
    \ r=one();\n        for (;exponent;exponent>>=1,a=multiply(a,a))\n           \
    \ if (exponent&1) r=multiply(r,a);\n        return r;\n    }\n\n    constexpr\
    \ std::optional<Residue> inverse(Residue a) const noexcept {\n        U x=m_,y=decode(a);\n\
    \        Residue p{},q=one();\n        while (y) {\n            const auto quotient=x/y,rem=x%y;\n\
    \            const auto next=subtract(p,multiply(encode(quotient),q));\n     \
    \       x=y;y=rem;p=q;q=next;\n        }\n        if (x!=1) return std::nullopt;\n\
    \        return p;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Montgomery64.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/Montgomery64.hpp.html\n#include\
    \ <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nclass Montgomery64 {\n    using U=std::uint64_t;\n    struct Wide { U hi,lo;\
    \ };\n    U m_,neg_inverse_=1,radix2_=0,one_=0;\n\n    static constexpr Wide wide_product(U\
    \ x,U y) noexcept {\n        const U x0=static_cast<std::uint32_t>(x),y0=static_cast<std::uint32_t>(y);\n\
    \        const U z=x0*y0,t=(x>>32)*y0+(z>>32);\n        const U s=x0*(y>>32)+static_cast<std::uint32_t>(t);\n\
    \        return {(x>>32)*(y>>32)+(t>>32)+(s>>32),(s<<32)|static_cast<std::uint32_t>(z)};\n\
    \    }\n\n    constexpr U reduce(Wide x) const noexcept {\n        const auto\
    \ offset=wide_product(x.lo*neg_inverse_,m_);\n        const bool carry=x.lo+offset.lo<x.lo;\n\
    \        const U hi=x.hi+offset.hi;\n        const U raw=hi+carry;\n        //\
    \ The quotient of (x + offset) by 2^64 can be 65 bits for large m.\n        const\
    \ bool overflow=hi<x.hi||raw<hi;\n        return overflow||raw>=m_?raw-m_:raw;\n\
    \    }\n\n    constexpr U add_raw(U a,U b) const noexcept { return a>=m_-b?a-(m_-b):a+b;\
    \ }\n\npublic:\n    class Residue {\n        U data_=0;\n        explicit constexpr\
    \ Residue(U x):data_(x) {}\n        friend class Montgomery64;\n    public:\n\
    \        constexpr Residue()=default;\n        friend constexpr bool operator==(Residue,Residue)=default;\n\
    \    };\n\n    explicit constexpr Montgomery64(U modulus):m_(modulus) {\n    \
    \    if (!(m_&1)) throw std::invalid_argument(\"Montgomery modulus must be positive\
    \ and odd\");\n        U inverse=1;\n        for (unsigned i=0;i<6;++i) inverse*=2-m_*inverse;\n\
    \        neg_inverse_=U{0}-inverse;\n        one_=(U{0}-m_)%m_;\n        radix2_=one_;\n\
    \        for (unsigned i=0;i<64;++i) radix2_=add_raw(radix2_,radix2_);\n    }\n\
    \n    constexpr U modulus() const noexcept { return m_; }\n    constexpr Residue\
    \ one() const noexcept { return Residue(one_); }\n\n    // Only combine residues\
    \ made for the same modulus.\n    constexpr Residue encode(U x) const noexcept\
    \ { return Residue(reduce(wide_product(x%m_,radix2_))); }\n    constexpr Residue\
    \ encode_signed(std::int64_t x) const noexcept {\n        const auto u=static_cast<U>(x);\n\
    \        if (x>=0) return encode(u);\n        const auto v=(U{0}-u)%m_;\n    \
    \    return encode(v?m_-v:0);\n    }\n    constexpr U decode(Residue x) const\
    \ noexcept { return reduce({0,x.data_}); }\n\n    constexpr Residue add(Residue\
    \ a,Residue b) const noexcept {\n        return Residue(add_raw(a.data_,b.data_));\n\
    \    }\n    constexpr Residue subtract(Residue a,Residue b) const noexcept {\n\
    \        return Residue(a.data_>=b.data_?a.data_-b.data_:m_-(b.data_-a.data_));\n\
    \    }\n    constexpr Residue multiply(Residue a,Residue b) const noexcept {\n\
    \        return Residue(reduce(wide_product(a.data_,b.data_)));\n    }\n\n   \
    \ constexpr Residue power(Residue a,U exponent) const noexcept {\n        auto\
    \ r=one();\n        for (;exponent;exponent>>=1,a=multiply(a,a))\n           \
    \ if (exponent&1) r=multiply(r,a);\n        return r;\n    }\n\n    constexpr\
    \ std::optional<Residue> inverse(Residue a) const noexcept {\n        U x=m_,y=decode(a);\n\
    \        Residue p{},q=one();\n        while (y) {\n            const auto quotient=x/y,rem=x%y;\n\
    \            const auto next=subtract(p,multiply(encode(quotient),q));\n     \
    \       x=y;y=rem;p=q;q=next;\n        }\n        if (x!=1) return std::nullopt;\n\
    \        return p;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/Montgomery64.hpp
  requiredBy:
  - tests/daily_montgomery64.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/Montgomery64.hpp
layout: document
title: "64 \u30D3\u30C3\u30C8\u5947\u6570\u6CD5\u306E Montgomery \u7B97\u8853"
---

## 問題

実行時に与えられる正の奇数 \\(m\\) に対して、加減乗算・べき乗・逆元を繰り返し求める。
\\(m\\) は uint64_t 全域の奇数を許し、128 ビット拡張整数型や AVX を使わない。

## API

- `Montgomery64(m)`: 正の奇数の法で構築する。ゼロまたは偶数なら `std::invalid_argument`。`modulus()` は構築時の法を返す。
- `encode(x)` / `encode_signed(x)` / `decode(r)`: 通常の残余値と Montgomery 表現を相互変換する。
  `encode` は `uint64_t`、`encode_signed` は `int64_t` の全範囲の値を正規化する。
  `decode` の値は $[0,m)$。デフォルト構築した `Residue` はゼロで、`one()` は乗法単位元。
- `add(a,b)` / `subtract(a,b)` / `multiply(a,b)` / `power(a,k)`:
  変換済み表現のまま演算する。`k` は `uint64_t`。指数0では底によらず `one()`。結果の数値を使うときは `decode`。
- `inverse(a)`: 逆元が存在しなければ std::nullopt。素数法である必要はない。
  \\(m=1\\) では唯一の剰余 0 を単位元とし、逆元も 0 を返す。

同じ数値の法に対して構築した Residue だけを一緒に使うこと。
異なる法からの混在を検査するタグは保存しない。`Residue` の `==` も法を比較しない。
小さい値の一度だけの乗算では、通常の剰余演算のほうが短い場合がある。

## 計算量

ワード幅を \\(W=64\\) として、前計算 \\(O(W)\\)、加減乗算と相互変換は \\(O(1)\\) ワード演算、
べき乗は $$k\ge2$$ で $$O(\log k)$$、逆元は拡張 Euclid 法で $$m\ge2$$ なら $$O(\log m)$$。それぞれ $$k\le1$$、$$m=1$$ なら定数時間。
追加空間は \\(O(1)\\)。
乗算は \\(R=2^{64}\\) による Montgomery 還元で、\\(m\\) が大きいときの 65 ビット商も
桁上がりを明示的に扱うことで範囲内に戻す。

## 使用例

~~~cpp
#include "daily/math/Montgomery64.hpp"
#include <cassert>
int main() {
    constexpr eez::daily::Montgomery64 ctx(21);
    constexpr auto a=ctx.encode(5);
    constexpr auto b=ctx.encode_signed(-4);
    static_assert(ctx.decode(ctx.multiply(a,b))==1);
    assert(ctx.inverse(a)==b);
}
~~~
