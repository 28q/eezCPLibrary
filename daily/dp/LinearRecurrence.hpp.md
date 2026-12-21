---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_math_complements.cpp
    title: tests/daily_math_complements.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/LinearRecurrence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/LinearRecurrence.hpp
  bundledCode: "#line 2 \"daily/dp/LinearRecurrence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/LinearRecurrence.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// c[j] multiplies f(k - d + j),\
    \ i.e. oldest first.\ntemplate<class T, class Add = std::plus<T>, class Mul =\
    \ std::multiplies<T>>\nT linear_recurrence_nth(const std::vector<T>& initial,\
    \ const std::vector<T>& c, std::uint64_t n,\n                        T zero =\
    \ T{}, T one = T{1}, Add add = {}, Mul mul = {}) {\n    const auto d = c.size();\n\
    \    if (!d || initial.size() != d) throw std::invalid_argument(\"linear recurrence\
    \ size mismatch\");\n    if (n < d) return initial[static_cast<std::size_t>(n)];\n\
    \    auto product = [&](const std::vector<T>& a, const std::vector<T>& b) {\n\
    \        std::vector<T> p;\n        if (d > p.max_size() / 2 + p.max_size() %\
    \ 2) throw std::length_error(\"recurrence too large\");\n        p.assign(d +\
    \ (d - 1), zero);\n        for (std::size_t i = 0; i < d; ++i)\n            for\
    \ (std::size_t j = 0; j < d; ++j) p[i + j] = add(p[i + j], mul(a[i], b[j]));\n\
    \        for (std::size_t h = p.size(); h > d; --h) {\n            const auto\
    \ i = h - 1;\n            for (std::size_t j = 0; j < d; ++j) p[i - d + j] = add(p[i\
    \ - d + j], mul(p[i], c[j]));\n        }\n        p.resize(d, zero);\n       \
    \ return p;\n    };\n    std::vector<T> a(d, zero), r(d, zero);\n    r[0] = one;\n\
    \    if (d == 1) a[0] = c[0]; else a[1] = one;\n    for (; n; n >>= 1) {\n   \
    \     if (n & 1) r = product(r, a);\n        if (n > 1) a = product(a, a);\n \
    \   }\n    T answer = zero;\n    for (std::size_t i = 0; i < d; ++i) answer =\
    \ add(answer, mul(r[i], initial[i]));\n    return answer;\n}\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/LinearRecurrence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/LinearRecurrence.hpp.html\n\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <functional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// c[j] multiplies f(k - d + j),\
    \ i.e. oldest first.\ntemplate<class T, class Add = std::plus<T>, class Mul =\
    \ std::multiplies<T>>\nT linear_recurrence_nth(const std::vector<T>& initial,\
    \ const std::vector<T>& c, std::uint64_t n,\n                        T zero =\
    \ T{}, T one = T{1}, Add add = {}, Mul mul = {}) {\n    const auto d = c.size();\n\
    \    if (!d || initial.size() != d) throw std::invalid_argument(\"linear recurrence\
    \ size mismatch\");\n    if (n < d) return initial[static_cast<std::size_t>(n)];\n\
    \    auto product = [&](const std::vector<T>& a, const std::vector<T>& b) {\n\
    \        std::vector<T> p;\n        if (d > p.max_size() / 2 + p.max_size() %\
    \ 2) throw std::length_error(\"recurrence too large\");\n        p.assign(d +\
    \ (d - 1), zero);\n        for (std::size_t i = 0; i < d; ++i)\n            for\
    \ (std::size_t j = 0; j < d; ++j) p[i + j] = add(p[i + j], mul(a[i], b[j]));\n\
    \        for (std::size_t h = p.size(); h > d; --h) {\n            const auto\
    \ i = h - 1;\n            for (std::size_t j = 0; j < d; ++j) p[i - d + j] = add(p[i\
    \ - d + j], mul(p[i], c[j]));\n        }\n        p.resize(d, zero);\n       \
    \ return p;\n    };\n    std::vector<T> a(d, zero), r(d, zero);\n    r[0] = one;\n\
    \    if (d == 1) a[0] = c[0]; else a[1] = one;\n    for (; n; n >>= 1) {\n   \
    \     if (n & 1) r = product(r, a);\n        if (n > 1) a = product(a, a);\n \
    \   }\n    T answer = zero;\n    for (std::size_t i = 0; i < d; ++i) answer =\
    \ add(answer, mul(r[i], initial[i]));\n    return answer;\n}\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/LinearRecurrence.hpp
  requiredBy:
  - tests/daily_math_complements.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/LinearRecurrence.hpp
layout: document
title: "\u7DDA\u5F62\u6F38\u5316\u5F0F\u306E\u7B2C n \u9805\uFF08\u534A\u74B0\uFF09"
---

長さ $D$ の初期列と線形漸化式に対して、添字 $n$ の項を求める。
係数の引き算や逆元を必要としないので、min-plus などの可換半環でも使える。

## API

- `linear_recurrence_nth(initial,c,n,zero,one,add,mul)`：$f_n$ を返す。
  $k\ge D$ で $f_k=\sum_{j=0}^{D-1}c_j f_{k-D+j}$。係数は古い項から順に渡す。
- 初期項と係数は同じ正の長さの `std::vector<T>`。空列または長さの不一致は `std::invalid_argument`。添字 $n$ は0始まりで `std::uint64_t`、$0\le n<D$ なら初期項を直接返す。
- 演算の省略時は `T{}`、`T{1}`、通常の加算・乗算。
  差し替える場合は可換半環の加法・乗法・各単位元を渡す。min-plus では `zero` に到達不能を表す値、`one` に数値の0を渡し、`mul` が到達不能や加算のオーバーフローを処理すること。

## 計算量

$n\ge D$ かつ $n\ge2$ で $O(D^2\log n)$ 回の半環演算、作業領域 $O(D)$。$n<D$ は定数時間、$n=D=1$ は定数回の演算。
Kitamasa 法相当の係数積と降次数処理を二分累乗で行う。

~~~cpp
#include <cassert>
#include "daily/dp/LinearRecurrence.hpp"
int main() {
    assert(eez::daily::linear_recurrence_nth(std::vector{0LL,1LL}, std::vector{1LL,1LL}, 10) == 55);
}
~~~
