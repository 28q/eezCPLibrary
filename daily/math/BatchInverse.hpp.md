---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/LagrangeInterpolation.hpp
    title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\
      \u4E0A\u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
  - icon: ':warning:'
    path: tests/daily_math_complements.cpp
    title: tests/daily_math_complements.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/BatchInverse.hpp\"\n\n#include <cstddef>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nnamespace batch_inverse_detail {\ntemplate<class\
    \ T>\nT inverse_of(const T& x) {\n    if constexpr (requires { x.inv(); }) return\
    \ x.inv();\n    else return T{1} / x;\n}\n}  // namespace batch_inverse_detail\n\
    \n// Entries equal to zero stay zero. The other entries must be units.\ntemplate<class\
    \ Seq>\nauto batch_inverse(const Seq& a) {\n    using T = typename Seq::value_type;\n\
    \    const std::size_t n = a.size();\n    std::vector<T> out(n);\n    T product{1};\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        if (a[i] == T{}) continue;\n\
    \        out[i] = product;\n        product = product * a[i];\n    }\n    product\
    \ = batch_inverse_detail::inverse_of(product);\n    for (std::size_t i = n; i\
    \ > 0; --i) {\n        const auto j = i - 1;\n        if (a[j] == T{}) continue;\n\
    \        out[j] = out[j] * product;\n        product = product * a[j];\n    }\n\
    \    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nnamespace batch_inverse_detail {\ntemplate<class T>\nT inverse_of(const\
    \ T& x) {\n    if constexpr (requires { x.inv(); }) return x.inv();\n    else\
    \ return T{1} / x;\n}\n}  // namespace batch_inverse_detail\n\n// Entries equal\
    \ to zero stay zero. The other entries must be units.\ntemplate<class Seq>\nauto\
    \ batch_inverse(const Seq& a) {\n    using T = typename Seq::value_type;\n   \
    \ const std::size_t n = a.size();\n    std::vector<T> out(n);\n    T product{1};\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        if (a[i] == T{}) continue;\n\
    \        out[i] = product;\n        product = product * a[i];\n    }\n    product\
    \ = batch_inverse_detail::inverse_of(product);\n    for (std::size_t i = n; i\
    \ > 0; --i) {\n        const auto j = i - 1;\n        if (a[j] == T{}) continue;\n\
    \        out[j] = out[j] * product;\n        product = product * a[j];\n    }\n\
    \    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BatchInverse.hpp
  requiredBy:
  - tests/daily_math_complements.cpp
  - daily/math/LagrangeInterpolation.hpp
  timestamp: '2026-12-19 00:36:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BatchInverse.hpp
layout: document
title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
---

体の要素列 $(a_i)$ に対し、全要素の逆元を一括して求める。
零の位置は零のまま返す。

## API

- `batch_inverse(a)`：同じ長さの `vector` を返す。非零の入力はすべて逆元をもつこと。
- 入力は `value_type`、`size()`、添字アクセスをもつ列。
- 型は $0,1$、零との等値比較、乗算、逆元（`inv()` または除算）を備えた可換体または可換環。
  合成数を法にしても、非零の入力をすべて単元に限れば使える。

## 計算量

長さ $N$ に対し $O(N)$ 回の乗算と $1$ 回の除算、出力を除く追加領域は $O(1)$。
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
