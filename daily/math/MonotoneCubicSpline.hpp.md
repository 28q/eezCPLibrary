---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_numeric_and_rencontres.cpp
    title: tests/daily_numeric_and_rencontres.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/MonotoneCubicSpline.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/MonotoneCubicSpline.hpp
  bundledCode: "#line 2 \"daily/math/MonotoneCubicSpline.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MonotoneCubicSpline.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass MonotoneCubicSpline\
    \ {\n    std::vector<long double> x_, y_, d_;\n\n    static bool same_sign(long\
    \ double a, long double b) {\n        return a != 0 && b != 0 && std::signbit(a)\
    \ == std::signbit(b);\n    }\n\n    static long double endpoint(long double a,\
    \ long double b, long double h, long double k) {\n        if (a == 0) return 0;\n\
    \        const auto scale = std::max(h, k);\n        const auto w = (h / scale)\
    \ / (h / scale + k / scale);\n        const auto d = a + w * a - w * b;\n    \
    \    if (!same_sign(a, d)) return 0;\n        if (!same_sign(a, b) && std::abs(d)\
    \ / 3 > std::abs(a)) return 3 * a;\n        return d;\n    }\n\n    std::size_t\
    \ interval(long double x) const {\n        if (!std::isfinite(x) || x < x_.front()\
    \ || x > x_.back())\n            throw std::out_of_range(\"spline argument outside\
    \ knots\");\n        return x == x_.back() ? x_.size() - 2\n            : std::upper_bound(x_.begin(),\
    \ x_.end(), x) - x_.begin() - 1;\n    }\n\npublic:\n    MonotoneCubicSpline(std::vector<long\
    \ double> x, std::vector<long double> y)\n        : x_(std::move(x)), y_(std::move(y)),\
    \ d_(x_.size()) {\n        const auto n = x_.size();\n        if (n < 2 || n !=\
    \ y_.size()) throw std::invalid_argument(\"invalid spline knots\");\n        for\
    \ (std::size_t i = 0; i < n; ++i)\n            if (!std::isfinite(x_[i]) || !std::isfinite(y_[i])\
    \ || (i && x_[i] <= x_[i - 1]))\n                throw std::invalid_argument(\"\
    invalid spline knots\");\n        std::vector<long double> h(n - 1), s(n - 1);\n\
    \        for (std::size_t i = 0; i + 1 < n; ++i) {\n            h[i] = x_[i +\
    \ 1] - x_[i];\n            s[i] = (y_[i + 1] - y_[i]) / h[i];\n            if\
    \ (!std::isfinite(h[i]) || !std::isfinite(s[i]))\n                throw std::overflow_error(\"\
    spline interval overflows\");\n        }\n        if (n == 2) { d_[0] = d_[1]\
    \ = s[0]; return; }\n        d_[0] = endpoint(s[0], s[1], h[0], h[1]);\n     \
    \   d_[n - 1] = endpoint(s[n - 2], s[n - 3], h[n - 2], h[n - 3]);\n        for\
    \ (std::size_t i = 1; i + 1 < n; ++i) if (same_sign(s[i - 1], s[i])) {\n     \
    \       const auto max_h = std::max(h[i - 1], h[i]);\n            const auto a\
    \ = h[i - 1] / max_h, b = h[i] / max_h;\n            const auto weight = (a +\
    \ 2*b) / (3 * (a+b));\n            const auto low = std::min(std::abs(s[i - 1]),\
    \ std::abs(s[i]));\n            d_[i] = low / (weight*(low/s[i - 1]) + (1-weight)*(low/s[i]));\n\
    \        }\n        for (const auto d : d_) if (!std::isfinite(d))\n         \
    \   throw std::overflow_error(\"spline tangent overflows\");\n    }\n\n    long\
    \ double value(long double x) const {\n        const auto i = interval(x);\n \
    \       const auto h = x_[i + 1] - x_[i], t = (x - x_[i]) / h;\n        const\
    \ auto a = y_[i], b = y_[i + 1];\n        if (a == b) return a;\n        const\
    \ auto s = (b - a) / h;\n        if (s == 0) return std::lerp(a, b, t);\n    \
    \    // The interior control points are between the endpoint values.\n       \
    \ const auto p = std::lerp(a, b, std::clamp((d_[i] / s) / 3, 0.0L, 1.0L));\n \
    \       const auto q = std::lerp(b, a, std::clamp((d_[i + 1] / s) / 3, 0.0L, 1.0L));\n\
    \        const auto u = std::lerp(a, p, t), v = std::lerp(p, q, t), w = std::lerp(q,\
    \ b, t);\n        return std::lerp(std::lerp(u, v, t), std::lerp(v, w, t), t);\n\
    \    }\n\n    long double derivative(long double x) const {\n        const auto\
    \ i = interval(x);\n        if (x == x_[i]) return d_[i];\n        if (x == x_[i\
    \ + 1]) return d_[i + 1];\n        const auto h = x_[i + 1] - x_[i], t = (x -\
    \ x_[i]) / h;\n        const auto s = (y_[i + 1] - y_[i]) / h;\n        const\
    \ auto result = d_[i]*(1-t)*(1-t) + d_[i+1]*t*t\n                          + (s\
    \ - d_[i]/3 - d_[i+1]/3) * (6*t*(1-t));\n        if (!std::isfinite(result)) throw\
    \ std::overflow_error(\"spline derivative overflows\");\n        return result;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MonotoneCubicSpline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MonotoneCubicSpline.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass MonotoneCubicSpline\
    \ {\n    std::vector<long double> x_, y_, d_;\n\n    static bool same_sign(long\
    \ double a, long double b) {\n        return a != 0 && b != 0 && std::signbit(a)\
    \ == std::signbit(b);\n    }\n\n    static long double endpoint(long double a,\
    \ long double b, long double h, long double k) {\n        if (a == 0) return 0;\n\
    \        const auto scale = std::max(h, k);\n        const auto w = (h / scale)\
    \ / (h / scale + k / scale);\n        const auto d = a + w * a - w * b;\n    \
    \    if (!same_sign(a, d)) return 0;\n        if (!same_sign(a, b) && std::abs(d)\
    \ / 3 > std::abs(a)) return 3 * a;\n        return d;\n    }\n\n    std::size_t\
    \ interval(long double x) const {\n        if (!std::isfinite(x) || x < x_.front()\
    \ || x > x_.back())\n            throw std::out_of_range(\"spline argument outside\
    \ knots\");\n        return x == x_.back() ? x_.size() - 2\n            : std::upper_bound(x_.begin(),\
    \ x_.end(), x) - x_.begin() - 1;\n    }\n\npublic:\n    MonotoneCubicSpline(std::vector<long\
    \ double> x, std::vector<long double> y)\n        : x_(std::move(x)), y_(std::move(y)),\
    \ d_(x_.size()) {\n        const auto n = x_.size();\n        if (n < 2 || n !=\
    \ y_.size()) throw std::invalid_argument(\"invalid spline knots\");\n        for\
    \ (std::size_t i = 0; i < n; ++i)\n            if (!std::isfinite(x_[i]) || !std::isfinite(y_[i])\
    \ || (i && x_[i] <= x_[i - 1]))\n                throw std::invalid_argument(\"\
    invalid spline knots\");\n        std::vector<long double> h(n - 1), s(n - 1);\n\
    \        for (std::size_t i = 0; i + 1 < n; ++i) {\n            h[i] = x_[i +\
    \ 1] - x_[i];\n            s[i] = (y_[i + 1] - y_[i]) / h[i];\n            if\
    \ (!std::isfinite(h[i]) || !std::isfinite(s[i]))\n                throw std::overflow_error(\"\
    spline interval overflows\");\n        }\n        if (n == 2) { d_[0] = d_[1]\
    \ = s[0]; return; }\n        d_[0] = endpoint(s[0], s[1], h[0], h[1]);\n     \
    \   d_[n - 1] = endpoint(s[n - 2], s[n - 3], h[n - 2], h[n - 3]);\n        for\
    \ (std::size_t i = 1; i + 1 < n; ++i) if (same_sign(s[i - 1], s[i])) {\n     \
    \       const auto max_h = std::max(h[i - 1], h[i]);\n            const auto a\
    \ = h[i - 1] / max_h, b = h[i] / max_h;\n            const auto weight = (a +\
    \ 2*b) / (3 * (a+b));\n            const auto low = std::min(std::abs(s[i - 1]),\
    \ std::abs(s[i]));\n            d_[i] = low / (weight*(low/s[i - 1]) + (1-weight)*(low/s[i]));\n\
    \        }\n        for (const auto d : d_) if (!std::isfinite(d))\n         \
    \   throw std::overflow_error(\"spline tangent overflows\");\n    }\n\n    long\
    \ double value(long double x) const {\n        const auto i = interval(x);\n \
    \       const auto h = x_[i + 1] - x_[i], t = (x - x_[i]) / h;\n        const\
    \ auto a = y_[i], b = y_[i + 1];\n        if (a == b) return a;\n        const\
    \ auto s = (b - a) / h;\n        if (s == 0) return std::lerp(a, b, t);\n    \
    \    // The interior control points are between the endpoint values.\n       \
    \ const auto p = std::lerp(a, b, std::clamp((d_[i] / s) / 3, 0.0L, 1.0L));\n \
    \       const auto q = std::lerp(b, a, std::clamp((d_[i + 1] / s) / 3, 0.0L, 1.0L));\n\
    \        const auto u = std::lerp(a, p, t), v = std::lerp(p, q, t), w = std::lerp(q,\
    \ b, t);\n        return std::lerp(std::lerp(u, v, t), std::lerp(v, w, t), t);\n\
    \    }\n\n    long double derivative(long double x) const {\n        const auto\
    \ i = interval(x);\n        if (x == x_[i]) return d_[i];\n        if (x == x_[i\
    \ + 1]) return d_[i + 1];\n        const auto h = x_[i + 1] - x_[i], t = (x -\
    \ x_[i]) / h;\n        const auto s = (y_[i + 1] - y_[i]) / h;\n        const\
    \ auto result = d_[i]*(1-t)*(1-t) + d_[i+1]*t*t\n                          + (s\
    \ - d_[i]/3 - d_[i+1]/3) * (6*t*(1-t));\n        if (!std::isfinite(result)) throw\
    \ std::overflow_error(\"spline derivative overflows\");\n        return result;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/MonotoneCubicSpline.hpp
  requiredBy:
  - tests/daily_numeric_and_rencontres.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/MonotoneCubicSpline.hpp
layout: document
title: "\u5358\u8ABF\u6027\u3092\u4FDD\u3064\u533A\u5206\u4E09\u6B21\u88DC\u9593 (PCHIP)"
---

## 問題

厳密昇順の標本位置と各位置の値に対して、隣接標本間の単調性を保つ区分三次補間の値と傾きを求める。

## API

- `eez::daily::MonotoneCubicSpline(x,y)`：同じ長さの `std::vector<long double>` を渡す。節点が2個未満、横座標が厳密昇順でない、または標本に非有限値があれば `invalid_argument`。節点2個の場合は線形補間。
  途中の節点で、隣り合う区間の増減の向きが異なるか、片方が平坦なら傾きを0とする。
- `value(t)`・`derivative(t)` は補間値・一階導関数。両端を含む標本範囲内のみで、範囲外や非有限の照会点は `out_of_range`。

隣接点を通る区分三次 Hermite 補間。値と一階導関数は数学上連続だが、二階導関数の連続性は保証しない。
浮動小数点のため丸めがある。節点間隔・区間や節点の傾き・一階導関数の計算結果が非有限になると `overflow_error`。

## 計算量

前処理とメモリ $O(n)$、各照会 $O(\log n)$。

## 使用例

~~~cpp
#include "daily/math/MonotoneCubicSpline.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::MonotoneCubicSpline s({0,1,3}, {0,2,2});
    assert(s.value(1) == 2 && s.value(2) == 2 && s.derivative(1) == 0);
}
~~~
