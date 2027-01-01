---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/MixedSlowdownCheckpoints.hpp
    title: "\u6642\u523B\u30FB\u4F4D\u7F6E\u30A4\u30D9\u30F3\u30C8\u3067\u5358\u4F4D\
      \u8DDD\u96E2\u6642\u9593\u304C\u5909\u308F\u308B\u5230\u9054\u6642\u523B\u306E\
      \u6709\u7406\u6570\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/QuadraticExtensionRoots.hpp
    title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
      \u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: tests/daily_rational64.cpp
    title: tests/daily_rational64.cpp
  - icon: ':warning:'
    path: tests/polynomial_extension_field.cpp
    title: tests/polynomial_extension_field.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/Rational64.hpp
  bundledCode: "#line 2 \"daily/math/Rational64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n\
    #include <compare>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n \
    \   static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Rational64.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n#include\
    \ <compare>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n \
    \   static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/Rational64.hpp
  requiredBy:
  - tests/polynomial_extension_field.cpp
  - tests/daily_rational64.cpp
  - tests/unified_field_extension.cpp
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  - daily/math/FieldExtension.hpp
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/algorithm/MixedSlowdownCheckpoints.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/Rational64.hpp
layout: document
title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
  \u306A\u6709\u7406\u6570"
---

## 問題

整数の分子・分母で与えられる有理数に対して、
約分した表現を保持したまま四則演算と大小比較を厳密に行う。
途中の交差積が 64 ビットを超えても、結果を約分して表現できれば求める。

## API

- `Rational64(numerator,denominator=1)`: 64 ビット以下の整数型から構築する。
  分母が負なら符号を分子に移して約分する。分母ゼロは `std::invalid_argument`。
  約分後の分子が `int64_t` に収まらない場合は構築でも `std::overflow_error`。
  デフォルト構築は \\(0/1\\)。
- `numerator()` / `denominator()`: 約分後の int64_t の分子と正の uint64_t の分母。
- `+` / `-` / `*` / `/`: 四則演算。単項の符号反転・複合代入・比較にも対応する。
  約分後に型の範囲を超えた場合は std::overflow_error、ゼロ除算は `std::domain_error`。たとえば `INT64_MIN/1` は保持できるが、その単項符号反転は保持できない。

任意精度型ではない。各演算後の値が保持範囲を超える場合、後続の演算で小さくなる予定でも例外を投げる。
ゼロは \\(0/1\\) に正規化する。

## 計算量

比較は固定回数の 64 ビット演算、各四則演算は最大公約数と二語の除算を使う。
ワード幅を \\(W=64\\) とすると \\(O(W)\\) ワード演算、補助空間 \\(O(1)\\)。
加減算では二つの分母の最大公約数を先に使い、乗除算では分子・分母を交差約分する。
交差積と符号付き和は 64 ビット二語で保持し、結果を約分してから範囲を検査する。

## 使用例

~~~cpp
#include "daily/math/Rational64.hpp"
#include <cassert>
int main() {
    using eez::daily::Rational64;
    constexpr Rational64 a(2,3),b(-5,7);
    static_assert(a+b==Rational64(-1,21));
    assert((a/b).numerator()==-14&&(a/b).denominator()==15);
}
~~~
