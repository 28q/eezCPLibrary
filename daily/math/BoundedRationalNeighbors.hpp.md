---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/bounded_rational_neighbors.cpp
    title: tests/bounded_rational_neighbors.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
    title: verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedRationalNeighbors.hpp
  bundledCode: "#line 2 \"daily/math/BoundedRationalNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\nstruct RationalFraction {\n    std::uint64_t numerator,denominator;\n\
    \    friend bool operator==(RationalFraction,RationalFraction)=default;\n};\n\
    struct BoundedRationalNeighbors { RationalFraction lower,upper; };\n\n// Floor\
    \ and ceiling among positive reduced fractions with independent caps.\n// A missing\
    \ lower/upper neighbor is represented by 0/1 or 1/0 respectively.\ninline BoundedRationalNeighbors\
    \ bounded_rational_neighbors(\n    std::uint64_t x,std::uint64_t y,std::uint64_t\
    \ max_p,std::uint64_t max_q) {\n    if(!x || !y || !max_p || !max_q)\n       \
    \ throw std::invalid_argument(\"positive target and bounds required\");\n    RationalFraction\
    \ lower{0,1},upper{1,0};\n    // Errors x*b-y*a and y*c-x*d for the current adjacent\
    \ a/b and c/d.\n    // Batched subtraction never increases either error or forms\
    \ a cross product.\n    auto left_error=x,right_error=y;\n    while(lower.numerator<=max_p-upper.numerator\
    \ &&\n          lower.denominator<=max_q-upper.denominator) {\n        const bool\
    \ go_right=left_error>=right_error;\n        auto& moving=go_right?lower:upper;\n\
    \        const auto& fixed=go_right?upper:lower;\n        auto& error=go_right?left_error:right_error;\n\
    \        const auto other=go_right?right_error:left_error;\n        auto k=error/other;\n\
    \        if(fixed.numerator)\n            k=std::min(k,(max_p-moving.numerator)/fixed.numerator);\n\
    \        if(fixed.denominator)\n            k=std::min(k,(max_q-moving.denominator)/fixed.denominator);\n\
    \        moving.numerator+=k*fixed.numerator;\n        moving.denominator+=k*fixed.denominator;\n\
    \        error-=k*other;\n        if(!error) return {moving,moving};\n    }\n\
    \    // Every fraction strictly between adjacent bounds has numerator and\n  \
    \  // denominator at least those of their mediant.\n    return {lower,upper};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedRationalNeighbors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\nstruct RationalFraction {\n    std::uint64_t numerator,denominator;\n\
    \    friend bool operator==(RationalFraction,RationalFraction)=default;\n};\n\
    struct BoundedRationalNeighbors { RationalFraction lower,upper; };\n\n// Floor\
    \ and ceiling among positive reduced fractions with independent caps.\n// A missing\
    \ lower/upper neighbor is represented by 0/1 or 1/0 respectively.\ninline BoundedRationalNeighbors\
    \ bounded_rational_neighbors(\n    std::uint64_t x,std::uint64_t y,std::uint64_t\
    \ max_p,std::uint64_t max_q) {\n    if(!x || !y || !max_p || !max_q)\n       \
    \ throw std::invalid_argument(\"positive target and bounds required\");\n    RationalFraction\
    \ lower{0,1},upper{1,0};\n    // Errors x*b-y*a and y*c-x*d for the current adjacent\
    \ a/b and c/d.\n    // Batched subtraction never increases either error or forms\
    \ a cross product.\n    auto left_error=x,right_error=y;\n    while(lower.numerator<=max_p-upper.numerator\
    \ &&\n          lower.denominator<=max_q-upper.denominator) {\n        const bool\
    \ go_right=left_error>=right_error;\n        auto& moving=go_right?lower:upper;\n\
    \        const auto& fixed=go_right?upper:lower;\n        auto& error=go_right?left_error:right_error;\n\
    \        const auto other=go_right?right_error:left_error;\n        auto k=error/other;\n\
    \        if(fixed.numerator)\n            k=std::min(k,(max_p-moving.numerator)/fixed.numerator);\n\
    \        if(fixed.denominator)\n            k=std::min(k,(max_q-moving.denominator)/fixed.denominator);\n\
    \        moving.numerator+=k*fixed.numerator;\n        moving.denominator+=k*fixed.denominator;\n\
    \        error-=k*other;\n        if(!error) return {moving,moving};\n    }\n\
    \    // Every fraction strictly between adjacent bounds has numerator and\n  \
    \  // denominator at least those of their mediant.\n    return {lower,upper};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BoundedRationalNeighbors.hpp
  requiredBy:
  - tests/bounded_rational_neighbors.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
documentation_of: daily/math/BoundedRationalNeighbors.hpp
layout: document
title: "\u5206\u5B50\u30FB\u5206\u6BCD\u306E\u72EC\u7ACB\u4E0A\u9650\u306E\u3082\u3068\
  \u3067\u6709\u7406\u6570\u3092\u631F\u3080 (BoundedRationalNeighbors)"
---

正の有理数と分子・分母の独立した上限に対して、上限内で対象以下の最大値と対象以上の最小値を、それぞれ既約分数で求める。
二つの上限を同じにする必要はありません。

```cpp
#include "daily/math/BoundedRationalNeighbors.hpp"

int main() {
    using namespace eez::daily;
    auto [lo, hi] = bounded_rational_neighbors(5, 7, 3, 5);
    return lo != RationalFraction{2, 3} || hi != RationalFraction{3, 4};
}
```

## API

`eez::daily::bounded_rational_neighbors(x, y, max_p, max_q)`。
すべての引数は正の `std::uint64_t` で、0 を渡すと
`std::invalid_argument` を送出します。対象は $x/y$ で、入力時の約分は不要。

戻り値の `lower, upper` はそれぞれ `RationalFraction`
（フィールドは `numerator, denominator`）です。
正の既約分数 `p/q` のうち、 `p <= max_p` かつ `q <= max_q` のものを
探します。下側がなければ `0/1`、上側がなければ `1/0` を返す。これらは番兵で、条件を満たす正の分数として返したものではない。
対象の既約分数が条件を満たす場合は、両方がその分数になります。

Stern–Brocot 木で隣り合う二分数を保ち、
同じ側へ進める回数をまとめて処理します。
隣り合う二分数の間のどの分数も、両端の分子・分母を
正の整数倍して足すことで表せます。分子同士と分母同士を足した
次候補が上限を超えれば、その間に条件を満たす候補はありません。

二つの端点の誤差を最初は x と y とし、毎回商と差で更新するため、
二つの分数の交差積を計算せず、全 `uint64_t` 範囲を扱えます。
端点座標の積と加算も更新前に上限で制限します。
$U=\max(x,y)\ge2$ で時間 $O(\log U)$、補助領域 $O(1)$。$x=y=1$ は定数時間。同じ向きの移動数に比例する反復は行わない。
実装は C++20 の 64 bit 整数のみを使い、拡張整数・浮動小数点・SIMD は不要です。
