---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_floating_interval.cpp
    title: tests/daily_floating_interval.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/FloatingInterval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/FloatingInterval.hpp
  bundledCode: "#line 2 \"daily/math/FloatingInterval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FloatingInterval.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Closed\
    \ enclosure of finite reals; either endpoint may be unbounded.\ntemplate<std::floating_point\
    \ F=double>\nclass FloatingInterval {\n    static_assert(std::numeric_limits<F>::is_iec559);\n\
    \    static constexpr F inf=std::numeric_limits<F>::infinity();\n    F lo_,hi_;\n\
    \n    static F down(F x) { return std::nextafter(x,-inf); }\n    static F up(F\
    \ x) { return std::nextafter(x,inf); }\n    static F extended_product(F x,F y)\
    \ { return x==0||y==0?F{0}:x*y; }\n\npublic:\n    explicit FloatingInterval(F\
    \ point):FloatingInterval(point,point) {}\n\n    FloatingInterval(F lo,F hi):lo_(lo),hi_(hi)\
    \ {\n        if (!(lo<=hi)||lo==inf||hi==-inf) throw std::invalid_argument(\"\
    invalid floating interval\");\n    }\n\n    static FloatingInterval entire() {\
    \ return {-inf,inf}; }\n    F lower() const noexcept { return lo_; }\n    F upper()\
    \ const noexcept { return hi_; }\n    bool contains(F x) const noexcept { return\
    \ std::isfinite(x)&&lo_<=x&&x<=hi_; }\n\n    friend FloatingInterval hull(FloatingInterval\
    \ a,FloatingInterval b) {\n        return {std::min(a.lo_,b.lo_),std::max(a.hi_,b.hi_)};\n\
    \    }\n    friend std::optional<FloatingInterval> intersection(FloatingInterval\
    \ a,FloatingInterval b) {\n        const F lo=std::max(a.lo_,b.lo_),hi=std::min(a.hi_,b.hi_);\n\
    \        if (lo>hi) return std::nullopt;\n        return FloatingInterval(lo,hi);\n\
    \    }\n\n    FloatingInterval operator-() const { return {-hi_,-lo_}; }\n\n \
    \   friend FloatingInterval operator+(FloatingInterval a,FloatingInterval b) {\n\
    \        return {down(a.lo_+b.lo_),up(a.hi_+b.hi_)};\n    }\n    friend FloatingInterval\
    \ operator-(FloatingInterval a,FloatingInterval b) {\n        return {down(a.lo_-b.hi_),up(a.hi_-b.lo_)};\n\
    \    }\n    friend FloatingInterval operator*(FloatingInterval a,FloatingInterval\
    \ b) {\n        if ((a.lo_==0&&a.hi_==0)||(b.lo_==0&&b.hi_==0)) return FloatingInterval(F{0});\n\
    \        const auto [lo,hi]=std::minmax({extended_product(a.lo_,b.lo_),extended_product(a.lo_,b.hi_),\n\
    \                                        extended_product(a.hi_,b.lo_),extended_product(a.hi_,b.hi_)});\n\
    \        const bool nonnegative=(a.lo_>=0&&b.lo_>=0)||(a.hi_<=0&&b.hi_<=0);\n\
    \        const bool nonpositive=(a.lo_>=0&&b.hi_<=0)||(a.hi_<=0&&b.lo_>=0);\n\
    \        return {nonnegative?std::max(F{0},down(lo)):down(lo),\n             \
    \   nonpositive?std::min(F{0},up(hi)):up(hi)};\n    }\n\n    FloatingInterval\
    \ reciprocal() const {\n        if (contains(F{0})) throw std::domain_error(\"\
    interval reciprocal includes zero\");\n        return {hi_==inf?F{0}:down(F{1}/hi_),lo_==-inf?F{0}:up(F{1}/lo_)};\n\
    \    }\n    friend FloatingInterval operator/(FloatingInterval a,FloatingInterval\
    \ b) {\n        return a*b.reciprocal();\n    }\n\n    FloatingInterval square()\
    \ const {\n        const F a=std::abs(lo_),b=std::abs(hi_);\n        const F near=std::min(a,b),far=std::max(a,b);\n\
    \        if (far==0) return FloatingInterval(F{0});\n        return {contains(F{0})?F{0}:std::max(F{0},down(near*near)),up(far*far)};\n\
    \    }\n\n    FloatingInterval square_root() const {\n        if (lo_<0) throw\
    \ std::domain_error(\"interval square root includes negative values\");\n    \
    \    if (hi_==0) return FloatingInterval(F{0});\n        return {lo_==0?F{0}:std::max(F{0},down(std::sqrt(lo_))),up(std::sqrt(hi_))};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FloatingInterval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/FloatingInterval.hpp.html\n#include\
    \ <algorithm>\n#include <cmath>\n#include <concepts>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Closed enclosure\
    \ of finite reals; either endpoint may be unbounded.\ntemplate<std::floating_point\
    \ F=double>\nclass FloatingInterval {\n    static_assert(std::numeric_limits<F>::is_iec559);\n\
    \    static constexpr F inf=std::numeric_limits<F>::infinity();\n    F lo_,hi_;\n\
    \n    static F down(F x) { return std::nextafter(x,-inf); }\n    static F up(F\
    \ x) { return std::nextafter(x,inf); }\n    static F extended_product(F x,F y)\
    \ { return x==0||y==0?F{0}:x*y; }\n\npublic:\n    explicit FloatingInterval(F\
    \ point):FloatingInterval(point,point) {}\n\n    FloatingInterval(F lo,F hi):lo_(lo),hi_(hi)\
    \ {\n        if (!(lo<=hi)||lo==inf||hi==-inf) throw std::invalid_argument(\"\
    invalid floating interval\");\n    }\n\n    static FloatingInterval entire() {\
    \ return {-inf,inf}; }\n    F lower() const noexcept { return lo_; }\n    F upper()\
    \ const noexcept { return hi_; }\n    bool contains(F x) const noexcept { return\
    \ std::isfinite(x)&&lo_<=x&&x<=hi_; }\n\n    friend FloatingInterval hull(FloatingInterval\
    \ a,FloatingInterval b) {\n        return {std::min(a.lo_,b.lo_),std::max(a.hi_,b.hi_)};\n\
    \    }\n    friend std::optional<FloatingInterval> intersection(FloatingInterval\
    \ a,FloatingInterval b) {\n        const F lo=std::max(a.lo_,b.lo_),hi=std::min(a.hi_,b.hi_);\n\
    \        if (lo>hi) return std::nullopt;\n        return FloatingInterval(lo,hi);\n\
    \    }\n\n    FloatingInterval operator-() const { return {-hi_,-lo_}; }\n\n \
    \   friend FloatingInterval operator+(FloatingInterval a,FloatingInterval b) {\n\
    \        return {down(a.lo_+b.lo_),up(a.hi_+b.hi_)};\n    }\n    friend FloatingInterval\
    \ operator-(FloatingInterval a,FloatingInterval b) {\n        return {down(a.lo_-b.hi_),up(a.hi_-b.lo_)};\n\
    \    }\n    friend FloatingInterval operator*(FloatingInterval a,FloatingInterval\
    \ b) {\n        if ((a.lo_==0&&a.hi_==0)||(b.lo_==0&&b.hi_==0)) return FloatingInterval(F{0});\n\
    \        const auto [lo,hi]=std::minmax({extended_product(a.lo_,b.lo_),extended_product(a.lo_,b.hi_),\n\
    \                                        extended_product(a.hi_,b.lo_),extended_product(a.hi_,b.hi_)});\n\
    \        const bool nonnegative=(a.lo_>=0&&b.lo_>=0)||(a.hi_<=0&&b.hi_<=0);\n\
    \        const bool nonpositive=(a.lo_>=0&&b.hi_<=0)||(a.hi_<=0&&b.lo_>=0);\n\
    \        return {nonnegative?std::max(F{0},down(lo)):down(lo),\n             \
    \   nonpositive?std::min(F{0},up(hi)):up(hi)};\n    }\n\n    FloatingInterval\
    \ reciprocal() const {\n        if (contains(F{0})) throw std::domain_error(\"\
    interval reciprocal includes zero\");\n        return {hi_==inf?F{0}:down(F{1}/hi_),lo_==-inf?F{0}:up(F{1}/lo_)};\n\
    \    }\n    friend FloatingInterval operator/(FloatingInterval a,FloatingInterval\
    \ b) {\n        return a*b.reciprocal();\n    }\n\n    FloatingInterval square()\
    \ const {\n        const F a=std::abs(lo_),b=std::abs(hi_);\n        const F near=std::min(a,b),far=std::max(a,b);\n\
    \        if (far==0) return FloatingInterval(F{0});\n        return {contains(F{0})?F{0}:std::max(F{0},down(near*near)),up(far*far)};\n\
    \    }\n\n    FloatingInterval square_root() const {\n        if (lo_<0) throw\
    \ std::domain_error(\"interval square root includes negative values\");\n    \
    \    if (hi_==0) return FloatingInterval(F{0});\n        return {lo_==0?F{0}:std::max(F{0},down(std::sqrt(lo_))),up(std::sqrt(hi_))};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/FloatingInterval.hpp
  requiredBy:
  - tests/daily_floating_interval.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FloatingInterval.hpp
layout: document
title: "\u5916\u5074\u4E38\u3081\u533A\u9593\u6F14\u7B97"
---

## 問題

実数の真値を含む上下界の区間に対して、四則演算や平方根の真値を引き続き含む区間を求める。
丸め誤差込みで符号が確定するか、結果の範囲が指定範囲内にあるかを判定できる。

## API

- `FloatingInterval<F>(point)` / `FloatingInterval<F>(lo,hi)`: 浮動小数点型 F の点または区間。
  下端に $-\infty$、上端に $+\infty$ を指定すると片側無限区間になる。無限大自体は区間の点ではない。
  点コンストラクタには有限値を渡す。不正な順序、NaN および無限大の1点指定は `std::invalid_argument`。
  entire() は全実数、lower()/upper() は端点、contains(x) は有限の値の包含判定。
- `+` / `-` / `*` / `/`: 区間同士の演算、単項 −。
  ゼロを含む区間による除算、およびその区間の reciprocal() は std::domain_error。
- `square()` / `square_root()`: 平方と非負区間の平方根。平方は x*x と異なり同じ値の二乗を扱う。
  平方根は負の値を含む区間を受け取ると std::domain_error。
- `hull(a,b)` / `intersection(a,b)`: 最小の包含区間と共通部分。共通部分がなければ `std::nullopt`。
  メンバー関数ではなく、修飾なしの `intersection(a,b)` のように呼び出す。閉区間なので端点の接触は1点の共通部分になる。

## 前提と精度

IEEE 754 で基本演算と平方根が正しく丸められ、非正規化数を失わない環境を前提にする。
fast-math 等で無限大や丸めの扱いを変えないこと。
各端点は必要に応じて nextafter で外向きに広げる。
丸めモードは変更しないが、浮動小数点例外フラグは立つ場合がある。

結果は真値を含むが、最も狭い区間とは限らない。有限な入力でも、結果が表現可能な範囲を超えると端点が無限大になり得る。同じ未知数に由来する二つの区間を一般の二項演算に
渡した場合、依存関係は追跡しない。最初の点入力は格納済みの浮動小数点値であり、
十進入力の変換前にさかのぼって誤差を推定する機能はない。

## 計算量

各操作は時間・補助空間ともに \\(O(1)\\)。

## 使用例

~~~cpp
#include "daily/math/FloatingInterval.hpp"
#include <cassert>
int main() {
    using I=eez::daily::FloatingInterval<>;
    auto r=(I(1e16)+I(1.0))-I(1e16);
    assert(r.contains(1.0));
    auto square=I(-1.0,2.0).square();
    assert(square.lower()==0.0&&square.contains(4.0));
}
~~~
