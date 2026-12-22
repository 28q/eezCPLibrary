---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_simplex_projection.cpp
    title: tests/daily_simplex_projection.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/SimplexProjection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexProjection.hpp
  bundledCode: "#line 2 \"daily/optimization/SimplexProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexProjection.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace simplex_projection_detail {\n\nusing R=long double;\nusing V=std::vector<R>;\n\
    \ninline void validate(std::span<const R> y,R mass) {\n    if (!std::isfinite(mass)||mass<0||\n\
    \        !std::all_of(y.begin(),y.end(),[](R x){return std::isfinite(x);}))\n\
    \        throw std::invalid_argument(\"invalid projection input\");\n}\n\ninline\
    \ V project(std::span<const R> y,R mass) {\n    V out(y.size());\n    if (!mass)\
    \ return out;\n    if (y.empty()) throw std::invalid_argument(\"positive mass\
    \ needs a coordinate\");\n    V sorted(y.begin(),y.end());\n    std::sort(sorted.begin(),sorted.end(),std::greater<R>{});\n\
    \    R remaining=mass;\n    std::size_t active=1;\n    while (active<sorted.size())\
    \ {\n        const R gap=sorted[active-1]-sorted[active],width=static_cast<R>(active);\n\
    \        if (gap!=0) {\n            if (!(gap<remaining/width)) break;\n     \
    \       remaining=std::max(0.L,std::fma(-width,gap,remaining));\n        }\n \
    \       ++active;\n    }\n    // Use a local origin instead of subtracting a global\
    \ Lagrange multiplier,\n    // which can round to the input's large shared offset.\n\
    \    const R pivot=sorted[active-1],level=remaining/static_cast<R>(active);\n\
    \    for (std::size_t i=0;i<y.size();++i) {\n        if (y[i]>=pivot) out[i]=std::min(mass,(y[i]-pivot)+level);\n\
    \    }\n    return out;\n}\n\n} // namespace simplex_projection_detail\n\n// Euclidean\
    \ projection onto {x_i >= 0, sum x_i = mass}.\ninline std::vector<long double>\
    \ simplex_projection(std::span<const long double> y,long double mass=1) {\n  \
    \  simplex_projection_detail::validate(y,mass);\n    return simplex_projection_detail::project(y,mass);\n\
    }\n\n// Euclidean projection onto {sum |x_i| <= radius}.\ninline std::vector<long\
    \ double> l1_ball_projection(std::span<const long double> y,long double radius=1)\
    \ {\n    simplex_projection_detail::validate(y,radius);\n    std::vector<long\
    \ double> z(y.size());\n    auto remaining=radius;\n    bool inside=true;\n  \
    \  for (std::size_t i=0;i<y.size();++i) {\n        z[i]=std::abs(y[i]);\n    \
    \    if (z[i]>remaining) inside=false;\n        else remaining-=z[i];\n    }\n\
    \    if (inside) return {y.begin(),y.end()};\n    auto out=simplex_projection_detail::project(z,radius);\n\
    \    for (std::size_t i=0;i<y.size();++i) out[i]=std::copysign(out[i],y[i]);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexProjection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/SimplexProjection.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace simplex_projection_detail {\n\nusing R=long double;\nusing V=std::vector<R>;\n\
    \ninline void validate(std::span<const R> y,R mass) {\n    if (!std::isfinite(mass)||mass<0||\n\
    \        !std::all_of(y.begin(),y.end(),[](R x){return std::isfinite(x);}))\n\
    \        throw std::invalid_argument(\"invalid projection input\");\n}\n\ninline\
    \ V project(std::span<const R> y,R mass) {\n    V out(y.size());\n    if (!mass)\
    \ return out;\n    if (y.empty()) throw std::invalid_argument(\"positive mass\
    \ needs a coordinate\");\n    V sorted(y.begin(),y.end());\n    std::sort(sorted.begin(),sorted.end(),std::greater<R>{});\n\
    \    R remaining=mass;\n    std::size_t active=1;\n    while (active<sorted.size())\
    \ {\n        const R gap=sorted[active-1]-sorted[active],width=static_cast<R>(active);\n\
    \        if (gap!=0) {\n            if (!(gap<remaining/width)) break;\n     \
    \       remaining=std::max(0.L,std::fma(-width,gap,remaining));\n        }\n \
    \       ++active;\n    }\n    // Use a local origin instead of subtracting a global\
    \ Lagrange multiplier,\n    // which can round to the input's large shared offset.\n\
    \    const R pivot=sorted[active-1],level=remaining/static_cast<R>(active);\n\
    \    for (std::size_t i=0;i<y.size();++i) {\n        if (y[i]>=pivot) out[i]=std::min(mass,(y[i]-pivot)+level);\n\
    \    }\n    return out;\n}\n\n} // namespace simplex_projection_detail\n\n// Euclidean\
    \ projection onto {x_i >= 0, sum x_i = mass}.\ninline std::vector<long double>\
    \ simplex_projection(std::span<const long double> y,long double mass=1) {\n  \
    \  simplex_projection_detail::validate(y,mass);\n    return simplex_projection_detail::project(y,mass);\n\
    }\n\n// Euclidean projection onto {sum |x_i| <= radius}.\ninline std::vector<long\
    \ double> l1_ball_projection(std::span<const long double> y,long double radius=1)\
    \ {\n    simplex_projection_detail::validate(y,radius);\n    std::vector<long\
    \ double> z(y.size());\n    auto remaining=radius;\n    bool inside=true;\n  \
    \  for (std::size_t i=0;i<y.size();++i) {\n        z[i]=std::abs(y[i]);\n    \
    \    if (z[i]>remaining) inside=false;\n        else remaining-=z[i];\n    }\n\
    \    if (inside) return {y.begin(),y.end()};\n    auto out=simplex_projection_detail::project(z,radius);\n\
    \    for (std::size_t i=0;i<y.size();++i) out[i]=std::copysign(out[i],y[i]);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/SimplexProjection.hpp
  requiredBy:
  - tests/daily_simplex_projection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/SimplexProjection.hpp
layout: document
title: "\u5358\u4F53\u30FBL1 \u7403\u3078\u306E\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\
  \u5C04\u5F71"
---

## 問題

実ベクトル \\(y\\) と非負の値 \\(s\\) に対して、距離 $$\lVert x-y\rVert_2$$ が最小となる
ベクトル \\(x\\) を求める。制約は非負で総和が \\(s\\) の単体、
または絶対値和が \\(s\\) 以下の L1 球のどちらか。

## API

- `simplex_projection(y,mass=1)`: \\(x_i\ge0,\ \sum_i x_i=\mathrm{mass}\\) への射影。
  質量が 0 ならゼロベクトル。空入力に正の質量を要求すると std::invalid_argument。
- `l1_ball_projection(y,radius=1)`: \\(\sum_i |x_i|\le\mathrm{radius}\\) への射影。
  入力がすでに球の中ならそのまま返す。外なら絶対値を単体へ射影し、元の符号を戻す。

入力は `span<const long double>`、出力は元の順序の `vector<long double>`。
座標と質量・半径が有限で、質量・半径は非負であること。違反は `std::invalid_argument`。
質量・半径が0の場合も入力を検査する。空入力へのL1球射影は任意の有効な半径で空配列。
浮動小数点のため、計算後の総和がビット単位で指定値と一致する保証はない。
極小の質量を多数の要素に分けると、個別の値が表現範囲を下回る場合がある。

## 計算量

座標数 \\(N\\) に対して、時間 \\(O(N\log N)\\)、補助空間 \\(O(N)\\)。
質量0の単体射影と、すでに球内にあるL1球射影は整列せず時間 $O(N)$。
KKT 条件から単体への解は \\(x_i=\max(0,y_i-\theta)\\)。
大きい座標から降順に並べ、隣接座標の差の分だけ有効な座標を引き上げる。
大きな共通オフセットのある場合も、丸められた大きな \\(\theta\\) を直接引く代わりに
近い有効座標との差を使う。

## 使用例

~~~cpp
#include "daily/optimization/SimplexProjection.hpp"
#include <cassert>
int main() {
    const std::vector<long double> y{2,1,0};
    const auto p=eez::daily::simplex_projection(y,2);
    assert((p==std::vector<long double>{1.5L,0.5L,0}));
}
~~~
