---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BatchInverse.hpp
    title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/PolynomialSamples.hpp
    title: "\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\u304B\u3089\u306E\u7B49\u6BD4\u91CD\
      \u307F\u4ED8\u304D\u533A\u9593\u548C\u30FB\u524D\u9032\u5DEE\u5206\u30FB\u96E2\
      \u6563\u7573\u307F\u8FBC\u307F"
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
    - https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/LagrangeInterpolation.hpp
  bundledCode: "#line 2 \"daily/math/LagrangeInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html\n\
    \n#line 2 \"daily/math/BatchInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html\n\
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
    \  product = product * a[j];\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n\
    #line 6 \"daily/math/LagrangeInterpolation.hpp\"\n#include <stdexcept>\n#include\
    \ <utility>\n#line 9 \"daily/math/LagrangeInterpolation.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass LagrangeInterpolation {\n    std::vector<T> x_,\
    \ weighted_;\npublic:\n    LagrangeInterpolation(std::vector<T> x, std::vector<T>\
    \ y)\n        : x_(std::move(x)), weighted_(std::move(y)) {\n        const auto\
    \ n = x_.size();\n        if (weighted_.size() != n) throw std::invalid_argument(\"\
    sample size mismatch\");\n        std::vector<T> denom(n, T{1});\n        for\
    \ (std::size_t i = 0; i < n; ++i) {\n            for (std::size_t j = 0; j < i;\
    \ ++j) {\n                const T d = x_[i] - x_[j];\n                if (d ==\
    \ T{}) throw std::invalid_argument(\"duplicate interpolation nodes\");\n     \
    \           denom[i] = denom[i] * d;\n                denom[j] = denom[j] * (T{}\
    \ - d);\n            }\n        }\n        const auto inv = batch_inverse(denom);\n\
    \        for (std::size_t i = 0; i < n; ++i) weighted_[i] = weighted_[i] * inv[i];\n\
    \    }\n\n    T eval(T x) const {\n        const auto n = x_.size();\n       \
    \ std::vector<T> prefix(n, T{1});\n        for (std::size_t i = 1; i < n; ++i)\
    \ prefix[i] = prefix[i - 1] * (x - x_[i - 1]);\n        T y{}, suffix{1};\n  \
    \      for (std::size_t i = n; i > 0; --i) {\n            const auto j = i - 1;\n\
    \            y = y + weighted_[j] * prefix[j] * suffix;\n            suffix =\
    \ suffix * (x - x_[j]);\n        }\n        return y;\n    }\n};\n\n// Samples\
    \ at 0, 1, ..., n-1 in an exact field.\ntemplate<class Seq>\nauto lagrange_consecutive(const\
    \ Seq& y, typename Seq::value_type x) {\n    using T = typename Seq::value_type;\n\
    \    const std::size_t n = y.size();\n    if (!n) return T{};\n    std::vector<T>\
    \ prefix(n, T{1}), inv_fact(n, T{1});\n    T fact{1};\n    for (std::size_t i\
    \ = 1; i < n; ++i) {\n        fact = fact * static_cast<T>(i);\n        prefix[i]\
    \ = prefix[i - 1] * (x - static_cast<T>(i - 1));\n    }\n    if (fact == T{})\
    \ throw std::invalid_argument(\"consecutive interpolation nodes repeat\");\n \
    \   inv_fact.back() = batch_inverse_detail::inverse_of(fact);\n    for (std::size_t\
    \ i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * static_cast<T>(i);\n\
    \    T result{}, suffix{1};\n    for (std::size_t i = n; i > 0; --i) {\n     \
    \   const auto j = i - 1, k = n - i;\n        const T term = y[j] * prefix[j]\
    \ * suffix * inv_fact[j] * inv_fact[k];\n        result = k & 1 ? result - term\
    \ : result + term;\n        suffix = suffix * (x - static_cast<T>(j));\n    }\n\
    \    return result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LagrangeInterpolation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html\n\
    \n#include \"BatchInverse.hpp\"\n#include <cstddef>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\n\
    class LagrangeInterpolation {\n    std::vector<T> x_, weighted_;\npublic:\n  \
    \  LagrangeInterpolation(std::vector<T> x, std::vector<T> y)\n        : x_(std::move(x)),\
    \ weighted_(std::move(y)) {\n        const auto n = x_.size();\n        if (weighted_.size()\
    \ != n) throw std::invalid_argument(\"sample size mismatch\");\n        std::vector<T>\
    \ denom(n, T{1});\n        for (std::size_t i = 0; i < n; ++i) {\n           \
    \ for (std::size_t j = 0; j < i; ++j) {\n                const T d = x_[i] - x_[j];\n\
    \                if (d == T{}) throw std::invalid_argument(\"duplicate interpolation\
    \ nodes\");\n                denom[i] = denom[i] * d;\n                denom[j]\
    \ = denom[j] * (T{} - d);\n            }\n        }\n        const auto inv =\
    \ batch_inverse(denom);\n        for (std::size_t i = 0; i < n; ++i) weighted_[i]\
    \ = weighted_[i] * inv[i];\n    }\n\n    T eval(T x) const {\n        const auto\
    \ n = x_.size();\n        std::vector<T> prefix(n, T{1});\n        for (std::size_t\
    \ i = 1; i < n; ++i) prefix[i] = prefix[i - 1] * (x - x_[i - 1]);\n        T y{},\
    \ suffix{1};\n        for (std::size_t i = n; i > 0; --i) {\n            const\
    \ auto j = i - 1;\n            y = y + weighted_[j] * prefix[j] * suffix;\n  \
    \          suffix = suffix * (x - x_[j]);\n        }\n        return y;\n    }\n\
    };\n\n// Samples at 0, 1, ..., n-1 in an exact field.\ntemplate<class Seq>\nauto\
    \ lagrange_consecutive(const Seq& y, typename Seq::value_type x) {\n    using\
    \ T = typename Seq::value_type;\n    const std::size_t n = y.size();\n    if (!n)\
    \ return T{};\n    std::vector<T> prefix(n, T{1}), inv_fact(n, T{1});\n    T fact{1};\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        fact = fact * static_cast<T>(i);\n\
    \        prefix[i] = prefix[i - 1] * (x - static_cast<T>(i - 1));\n    }\n   \
    \ if (fact == T{}) throw std::invalid_argument(\"consecutive interpolation nodes\
    \ repeat\");\n    inv_fact.back() = batch_inverse_detail::inverse_of(fact);\n\
    \    for (std::size_t i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * static_cast<T>(i);\n\
    \    T result{}, suffix{1};\n    for (std::size_t i = n; i > 0; --i) {\n     \
    \   const auto j = i - 1, k = n - i;\n        const T term = y[j] * prefix[j]\
    \ * suffix * inv_fact[j] * inv_fact[k];\n        result = k & 1 ? result - term\
    \ : result + term;\n        suffix = suffix * (x - static_cast<T>(j));\n    }\n\
    \    return result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/BatchInverse.hpp
  isVerificationFile: false
  path: daily/math/LagrangeInterpolation.hpp
  requiredBy:
  - tests/daily_fps_steps.cpp
  - tests/daily_math_complements.cpp
  - daily/fps/PolynomialSamples.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/LagrangeInterpolation.hpp
layout: document
title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\u4E0A\
  \u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
---

互いに異なる標本点とその値に対して、全標本を通る次数制限付きの多項式を指定点で評価する。 標本数を $N$ とすると次数は $N$ 未満。
標本点が $0,1,\ldots,N-1$ のときは一次時間で求められる。

## API

- `eez::daily::LagrangeInterpolation(xs,ys)`：任意の固定点を前計算し、`eval(x)` で値を返す。
  同じ点が繰り返されたり長さが一致しなければ `std::invalid_argument`。
- `eez::daily::lagrange_consecutive(ys,x)`：標本点を $0,\ldots,N-1$ として値を返す。
  標数が正の場合は $N$ が標数以下であること。点が繰り返される条件なら `std::invalid_argument`。
- 評価点が標本点と一致してもよい。空の標本は零多項式とする。
  正確な加減乗算と逆元（`inv()` または $1$ からの除算）を使う。体なら異なる標本点で十分。可換環では任意点版の全標本点の差、連続点版の $(N-1)!$ が可逆であることが必要。合成数法では「非零」と「可逆」を区別し、呼び出し側で保証する。

## 計算量

任意点版は前計算 $O(N^2)$、照会1回 $O(N)$。連続点版は全体で $O(N)$。
いずれも $O(N)$ 領域。逆元は任意点版の前計算で1回、連続点版は空でない入力なら1回。任意点版の照会と空の連続点版では逆元は不要。

~~~cpp
#include <cassert>
#include "daily/math/LagrangeInterpolation.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    // 1, 4, 9 are the values of (x+1)^2 at 0, 1, 2.
    using M = eez::daily::ntt998::mint;
    const std::vector<M> y{1,4,9};
    assert(eez::daily::lagrange_consecutive(y, 3) == 16);
}
~~~
