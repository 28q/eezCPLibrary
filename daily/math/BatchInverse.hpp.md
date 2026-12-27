---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/PolynomialSamples.hpp
    title: "\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\u304B\u3089\u306E\u7B49\u6BD4\u91CD\
      \u307F\u4ED8\u304D\u533A\u9593\u548C\u30FB\u524D\u9032\u5DEE\u5206\u30FB\u96E2\
      \u6563\u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/math/LagrangeInterpolation.hpp
    title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\
      \u4E0A\u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
  - icon: ':warning:'
    path: tests/daily_fps_steps.cpp
    title: tests/daily_fps_steps.cpp
  - icon: ':warning:'
    path: tests/daily_math_complements.cpp
    title: tests/daily_math_complements.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BatchInverse.hpp
  bundledCode: "#line 2 \"daily/math/BatchInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html\n\
    \n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\nnamespace\
    \ batch_inverse_detail {\ntemplate<class T>\nT inverse_of(const T& x) {\n    if\
    \ constexpr (requires { x.inv(); }) return x.inv();\n    else return T{1} / x;\n\
    }\n}  // namespace batch_inverse_detail\n\n// Entries equal to zero stay zero.\
    \ The other entries must be units.\ntemplate<class Seq>\nauto batch_inverse(const\
    \ Seq& a) {\n    using T = typename Seq::value_type;\n    const std::size_t n\
    \ = a.size();\n    std::vector<T> out(n);\n    T product{1};\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] == T{}) continue;\n        out[i] = product;\n\
    \        product = product * a[i];\n    }\n    product = batch_inverse_detail::inverse_of(product);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto j = i - 1;\n  \
    \      if (a[j] == T{}) continue;\n        out[j] = out[j] * product;\n      \
    \  product = product * a[j];\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BatchInverse.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html\n\n#include\
    \ <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\nnamespace batch_inverse_detail\
    \ {\ntemplate<class T>\nT inverse_of(const T& x) {\n    if constexpr (requires\
    \ { x.inv(); }) return x.inv();\n    else return T{1} / x;\n}\n}  // namespace\
    \ batch_inverse_detail\n\n// Entries equal to zero stay zero. The other entries\
    \ must be units.\ntemplate<class Seq>\nauto batch_inverse(const Seq& a) {\n  \
    \  using T = typename Seq::value_type;\n    const std::size_t n = a.size();\n\
    \    std::vector<T> out(n);\n    T product{1};\n    for (std::size_t i = 0; i\
    \ < n; ++i) {\n        if (a[i] == T{}) continue;\n        out[i] = product;\n\
    \        product = product * a[i];\n    }\n    product = batch_inverse_detail::inverse_of(product);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto j = i - 1;\n  \
    \      if (a[j] == T{}) continue;\n        out[j] = out[j] * product;\n      \
    \  product = product * a[j];\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BatchInverse.hpp
  requiredBy:
  - tests/daily_fps_steps.cpp
  - tests/daily_math_complements.cpp
  - daily/math/LagrangeInterpolation.hpp
  - daily/fps/PolynomialSamples.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BatchInverse.hpp
layout: document
title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
---

体、または零と単元だけからなる可換環の要素列 $(a_i)$ に対し、非零要素の逆元を一括して求める。
零の位置は零のまま返す。

## API

- `batch_inverse(a)`：同じ長さの `vector` を返す。非零の入力はすべて逆元をもつこと。
- 入力は `value_type`、`size()`、添字アクセスをもつ列。
- 型 `T` は `T{}` を零元、`T{1}` を単位元とする。`const T` に対して `inv()` を呼べるならそれを使い、それ以外では `T{1}/x` で逆元を計算する。通常の整数除算で任意の整数の逆元を求める API ではない。
  合成数を法にしても、非零の入力をすべて単元に限れば使える。

## 計算量

長さ $N$ に対し走査は $O(N)$、非零要素ごとに乗算3回、全体で逆元計算1回。出力を除く追加領域は $O(1)$。空列や全要素が零の場合も、単位元の逆元を一度計算する。
各要素を個別に除算する代わりに、非零要素の積だけを一度反転する。

~~~cpp
#include <cassert>
#include "daily/math/BatchInverse.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    auto b = eez::daily::batch_inverse(std::vector<M>{2, 0, 4});
    assert(b[0] * 2 == 1 && b[1] == 0 && b[2] * 4 == 1);
}
~~~
