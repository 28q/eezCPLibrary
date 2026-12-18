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
    links: []
  bundledCode: "#line 2 \"daily/math/AdaptiveSimpson.hpp\"\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct AdaptiveSimpsonResult\
    \ {\n    long double value, estimated_error;\n    std::size_t evaluations;\n \
    \   bool converged;\n};\n\n// Local Richardson difference is an estimator, not\
    \ a certified error bound.\ntemplate<class F>\nAdaptiveSimpsonResult adaptive_simpson(\n\
    \    F&& f, long double l, long double r, long double absolute_tolerance,\n  \
    \  std::size_t max_evaluations = 100001, unsigned max_depth = 40) {\n    if (!std::isfinite(l)\
    \ || !std::isfinite(r) || !std::isfinite(absolute_tolerance)\n        || absolute_tolerance\
    \ <= 0 || max_evaluations < 3)\n        throw std::invalid_argument(\"invalid\
    \ adaptive Simpson data\");\n    if (l == r) return {0, 0, 0, true};\n    const\
    \ auto sign = l < r ? 1 : -1;\n    if (sign < 0) std::swap(l, r);\n    const auto\
    \ midpoint = std::midpoint(l, r);\n    const auto eval = [&f](long double x) {\n\
    \        const long double y = f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"\
    nonfinite integrand sample\");\n        return y;\n    };\n    const auto panel\
    \ = [](long double a, long double b, long double fa,\n                       \
    \   long double fm, long double fb) {\n        const auto value = (b - a) * (fa\
    \ / 6 + fm * (2.0L / 3) + fb / 6);\n        if (!std::isfinite(value)) throw std::overflow_error(\"\
    Simpson panel overflows\");\n        return value;\n    };\n    const auto fl\
    \ = eval(l), fm = eval(midpoint), fr = eval(r);\n    struct Item { long double\
    \ a, m, b, fa, fm, fb, coarse, tol; unsigned depth; };\n    std::vector<Item>\
    \ stack{{l, midpoint, r, fl, fm, fr,\n                             panel(l, r,\
    \ fl, fm, fr), absolute_tolerance, 0}};\n    AdaptiveSimpsonResult result{0, 0,\
    \ 3, true};\n    constexpr auto inf = std::numeric_limits<long double>::infinity();\n\
    \    while (!stack.empty()) {\n        const auto cur = stack.back();\n      \
    \  stack.pop_back();\n        const auto [a, m, b, fa, mid, fb, coarse, tol, depth]\
    \ = cur;\n        const auto x = std::midpoint(a, m), y = std::midpoint(m, b);\n\
    \        if (!(a < x && x < m && m < y && y < b)\n            || max_evaluations\
    \ - result.evaluations < 2) {\n            result.value += coarse;\n         \
    \   result.estimated_error = inf;\n            result.converged = false;\n   \
    \         continue;\n        }\n        const auto fx = eval(x), fy = eval(y);\n\
    \        result.evaluations += 2;\n        const auto left = panel(a, m, fa, fx,\
    \ mid), right = panel(m, b, mid, fy, fb);\n        const auto fine = left + right,\
    \ correction = (fine - coarse) / 15;\n        if (!std::isfinite(correction))\
    \ throw std::overflow_error(\"Simpson refinement overflows\");\n        if (std::abs(correction)\
    \ <= tol || depth == max_depth || tol / 2 == 0) {\n            result.value +=\
    \ fine + correction;\n            result.estimated_error += std::abs(correction);\n\
    \            result.converged &= std::abs(correction) <= tol;\n        } else\
    \ {\n            stack.push_back({m, y, b, mid, fy, fb, right, tol / 2, depth\
    \ + 1});\n            stack.push_back({a, x, m, fa, fx, mid, left, tol / 2, depth\
    \ + 1});\n        }\n    }\n    if (!std::isfinite(result.value)) throw std::overflow_error(\"\
    Simpson result overflows\");\n    result.value *= sign;\n    return result;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once\n#include <cmath>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct AdaptiveSimpsonResult {\n    long double value, estimated_error;\n\
    \    std::size_t evaluations;\n    bool converged;\n};\n\n// Local Richardson\
    \ difference is an estimator, not a certified error bound.\ntemplate<class F>\n\
    AdaptiveSimpsonResult adaptive_simpson(\n    F&& f, long double l, long double\
    \ r, long double absolute_tolerance,\n    std::size_t max_evaluations = 100001,\
    \ unsigned max_depth = 40) {\n    if (!std::isfinite(l) || !std::isfinite(r) ||\
    \ !std::isfinite(absolute_tolerance)\n        || absolute_tolerance <= 0 || max_evaluations\
    \ < 3)\n        throw std::invalid_argument(\"invalid adaptive Simpson data\"\
    );\n    if (l == r) return {0, 0, 0, true};\n    const auto sign = l < r ? 1 :\
    \ -1;\n    if (sign < 0) std::swap(l, r);\n    const auto midpoint = std::midpoint(l,\
    \ r);\n    const auto eval = [&f](long double x) {\n        const long double\
    \ y = f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"nonfinite\
    \ integrand sample\");\n        return y;\n    };\n    const auto panel = [](long\
    \ double a, long double b, long double fa,\n                          long double\
    \ fm, long double fb) {\n        const auto value = (b - a) * (fa / 6 + fm * (2.0L\
    \ / 3) + fb / 6);\n        if (!std::isfinite(value)) throw std::overflow_error(\"\
    Simpson panel overflows\");\n        return value;\n    };\n    const auto fl\
    \ = eval(l), fm = eval(midpoint), fr = eval(r);\n    struct Item { long double\
    \ a, m, b, fa, fm, fb, coarse, tol; unsigned depth; };\n    std::vector<Item>\
    \ stack{{l, midpoint, r, fl, fm, fr,\n                             panel(l, r,\
    \ fl, fm, fr), absolute_tolerance, 0}};\n    AdaptiveSimpsonResult result{0, 0,\
    \ 3, true};\n    constexpr auto inf = std::numeric_limits<long double>::infinity();\n\
    \    while (!stack.empty()) {\n        const auto cur = stack.back();\n      \
    \  stack.pop_back();\n        const auto [a, m, b, fa, mid, fb, coarse, tol, depth]\
    \ = cur;\n        const auto x = std::midpoint(a, m), y = std::midpoint(m, b);\n\
    \        if (!(a < x && x < m && m < y && y < b)\n            || max_evaluations\
    \ - result.evaluations < 2) {\n            result.value += coarse;\n         \
    \   result.estimated_error = inf;\n            result.converged = false;\n   \
    \         continue;\n        }\n        const auto fx = eval(x), fy = eval(y);\n\
    \        result.evaluations += 2;\n        const auto left = panel(a, m, fa, fx,\
    \ mid), right = panel(m, b, mid, fy, fb);\n        const auto fine = left + right,\
    \ correction = (fine - coarse) / 15;\n        if (!std::isfinite(correction))\
    \ throw std::overflow_error(\"Simpson refinement overflows\");\n        if (std::abs(correction)\
    \ <= tol || depth == max_depth || tol / 2 == 0) {\n            result.value +=\
    \ fine + correction;\n            result.estimated_error += std::abs(correction);\n\
    \            result.converged &= std::abs(correction) <= tol;\n        } else\
    \ {\n            stack.push_back({m, y, b, mid, fy, fb, right, tol / 2, depth\
    \ + 1});\n            stack.push_back({a, x, m, fa, fx, mid, left, tol / 2, depth\
    \ + 1});\n        }\n    }\n    if (!std::isfinite(result.value)) throw std::overflow_error(\"\
    Simpson result overflows\");\n    result.value *= sign;\n    return result;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/AdaptiveSimpson.hpp
  requiredBy:
  - tests/daily_numeric_and_rencontres.cpp
  timestamp: '2026-12-19 02:28:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/AdaptiveSimpson.hpp
layout: document
title: "\u9069\u5FDC Simpson \u6CD5\u306B\u3088\u308B\u6570\u5024\u7A4D\u5206"
---

## 問題

関数 \(f\)、端点 \(a,b\) と許容誤差が与えられる。定積分 \(\int_a^b f(x)\,dx\) の近似値を求める。

## API

`adaptive_simpson(f,a,b,eps,budget,depth)`

`value`、Richardson 差からの `estimated_error`、評価回数 `evaluations`、収束フラグ `converged` を返す。
上限までに局所判定を通過できなければ `converged=false`。細分不能・評価回数の不足で未確認の区間があれば誤差推定を無限大とする。
滑らかで端点を含む評価が有限な関数向け。推定値は誤差の上界ではなく、狭いピークや振動を見逃しうる。既知の不連続点では呼出側で分割する。
反転区間では符号を反転し、長さ 0 なら評価しない。

## 計算量

関数評価 \(E\) 回と追加時間 \(O(E)\)、メモリ \(O(D+1)\)（\(D\) は深さ）。

## 使用例

~~~cpp
#include "daily/math/AdaptiveSimpson.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto r = eez::daily::adaptive_simpson([](long double x) { return x*x; },0,1,1e-12L);
    assert(r.converged && std::abs(r.value - 1.0L/3) < 1e-12L);
}
~~~
