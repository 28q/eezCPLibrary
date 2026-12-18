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
  bundledCode: "#line 2 \"daily/linear-algebra/LeastSquaresQR.hpp\"\n#include <algorithm>\n\
    #include <cmath>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LeastSquaresResult {\n    std::vector<long double> x;\n    std::size_t\
    \ rank;\n    long double residual_norm;\n};\n\n// Pivoted Householder QR. In rank-deficient\
    \ problems, free pivot coordinates are set to zero.\ninline LeastSquaresResult\
    \ least_squares_qr(\n    std::vector<std::vector<long double>> a, std::vector<long\
    \ double> b,\n    long double relative_tolerance = 64 * std::numeric_limits<long\
    \ double>::epsilon()) {\n    const auto m = a.size(), n = m ? a[0].size() : 0;\n\
    \    if (b.size() != m || !(relative_tolerance >= 0 && relative_tolerance < 1))\n\
    \        throw std::invalid_argument(\"invalid least-squares data\");\n    long\
    \ double scale = 0, rhs_scale = 0;\n    for (const auto& row : a) {\n        if\
    \ (row.size() != n) throw std::invalid_argument(\"ragged matrix\");\n        for\
    \ (const auto x : row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite matrix\");\n            scale = std::max(scale, std::abs(x));\n    \
    \    }\n    }\n    for (const auto x : b) {\n        if (!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite rhs\");\n        rhs_scale = std::max(rhs_scale,\
    \ std::abs(x));\n    }\n    if (scale != 0) for (auto& row : a) for (auto& x :\
    \ row) x /= scale;\n    if (rhs_scale != 0) for (auto& x : b) x /= rhs_scale;\n\
    \    std::vector<std::size_t> p(n);\n    std::iota(p.begin(), p.end(), std::size_t{0});\n\
    \    std::vector<long double> v(m), z(n), x(n);\n    std::size_t r = 0;\n    long\
    \ double initial_norm = 0;\n    for (; r < std::min(m, n); ++r) {\n        std::size_t\
    \ pivot = r;\n        long double norm = 0;\n        for (auto j = r; j < n; ++j)\
    \ {\n            long double t = 0;\n            for (auto i = r; i < m; ++i)\
    \ t = std::hypot(t, a[i][j]);\n            if (t > norm) { norm = t; pivot = j;\
    \ }\n        }\n        if (r == 0) initial_norm = norm;\n        if (norm <=\
    \ relative_tolerance * initial_norm) break;\n        std::swap(p[r], p[pivot]);\n\
    \        for (auto& row : a) std::swap(row[r], row[pivot]);\n        const auto\
    \ sign = std::copysign(1.0L, a[r][r]);\n        for (auto i = r; i < m; ++i) v[i]\
    \ = a[i][r] / norm;\n        v[r] += sign;\n        const auto den = std::sqrt(2\
    \ * std::abs(v[r]));\n        for (auto i = r; i < m; ++i) v[i] /= den;\n    \
    \    for (auto j = r + 1; j < n; ++j) {\n            long double s = 0;\n    \
    \        for (auto i = r; i < m; ++i) s += v[i] * a[i][j];\n            for (auto\
    \ i = r; i < m; ++i) a[i][j] -= (2 * s) * v[i];\n        }\n        long double\
    \ s = 0;\n        for (auto i = r; i < m; ++i) s += v[i] * b[i];\n        for\
    \ (auto i = r; i < m; ++i) b[i] -= (2 * s) * v[i];\n        a[r][r] = -sign *\
    \ norm;\n    }\n    for (auto i = r; i-- > 0;) {\n        auto sum = b[i];\n \
    \       for (auto j = i + 1; j < r; ++j) sum -= a[i][j] * z[j];\n        z[i]\
    \ = sum / a[i][i];\n        if (!std::isfinite(z[i])) throw std::overflow_error(\"\
    least-squares solution overflows\");\n        if (z[i] != 0 && rhs_scale != 0)\
    \ {\n            int ze, be, ae;\n            const auto zm = std::frexp(z[i],\
    \ &ze), bm = std::frexp(rhs_scale, &be);\n            const auto am = std::frexp(scale,\
    \ &ae);\n            x[p[i]] = std::ldexp((zm * bm) / am, ze + be - ae);\n   \
    \     }\n        if (!std::isfinite(x[p[i]]))\n            throw std::overflow_error(\"\
    least-squares solution overflows\");\n    }\n    long double residual = 0;\n \
    \   for (auto i = r; i < m; ++i) residual = std::hypot(residual, b[i]);\n    residual\
    \ *= rhs_scale;\n    if (!std::isfinite(residual)) throw std::overflow_error(\"\
    least-squares residual overflows\");\n    return {std::move(x), r, residual};\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct LeastSquaresResult {\n   \
    \ std::vector<long double> x;\n    std::size_t rank;\n    long double residual_norm;\n\
    };\n\n// Pivoted Householder QR. In rank-deficient problems, free pivot coordinates\
    \ are set to zero.\ninline LeastSquaresResult least_squares_qr(\n    std::vector<std::vector<long\
    \ double>> a, std::vector<long double> b,\n    long double relative_tolerance\
    \ = 64 * std::numeric_limits<long double>::epsilon()) {\n    const auto m = a.size(),\
    \ n = m ? a[0].size() : 0;\n    if (b.size() != m || !(relative_tolerance >= 0\
    \ && relative_tolerance < 1))\n        throw std::invalid_argument(\"invalid least-squares\
    \ data\");\n    long double scale = 0, rhs_scale = 0;\n    for (const auto& row\
    \ : a) {\n        if (row.size() != n) throw std::invalid_argument(\"ragged matrix\"\
    );\n        for (const auto x : row) {\n            if (!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite matrix\");\n            scale = std::max(scale,\
    \ std::abs(x));\n        }\n    }\n    for (const auto x : b) {\n        if (!std::isfinite(x))\
    \ throw std::invalid_argument(\"nonfinite rhs\");\n        rhs_scale = std::max(rhs_scale,\
    \ std::abs(x));\n    }\n    if (scale != 0) for (auto& row : a) for (auto& x :\
    \ row) x /= scale;\n    if (rhs_scale != 0) for (auto& x : b) x /= rhs_scale;\n\
    \    std::vector<std::size_t> p(n);\n    std::iota(p.begin(), p.end(), std::size_t{0});\n\
    \    std::vector<long double> v(m), z(n), x(n);\n    std::size_t r = 0;\n    long\
    \ double initial_norm = 0;\n    for (; r < std::min(m, n); ++r) {\n        std::size_t\
    \ pivot = r;\n        long double norm = 0;\n        for (auto j = r; j < n; ++j)\
    \ {\n            long double t = 0;\n            for (auto i = r; i < m; ++i)\
    \ t = std::hypot(t, a[i][j]);\n            if (t > norm) { norm = t; pivot = j;\
    \ }\n        }\n        if (r == 0) initial_norm = norm;\n        if (norm <=\
    \ relative_tolerance * initial_norm) break;\n        std::swap(p[r], p[pivot]);\n\
    \        for (auto& row : a) std::swap(row[r], row[pivot]);\n        const auto\
    \ sign = std::copysign(1.0L, a[r][r]);\n        for (auto i = r; i < m; ++i) v[i]\
    \ = a[i][r] / norm;\n        v[r] += sign;\n        const auto den = std::sqrt(2\
    \ * std::abs(v[r]));\n        for (auto i = r; i < m; ++i) v[i] /= den;\n    \
    \    for (auto j = r + 1; j < n; ++j) {\n            long double s = 0;\n    \
    \        for (auto i = r; i < m; ++i) s += v[i] * a[i][j];\n            for (auto\
    \ i = r; i < m; ++i) a[i][j] -= (2 * s) * v[i];\n        }\n        long double\
    \ s = 0;\n        for (auto i = r; i < m; ++i) s += v[i] * b[i];\n        for\
    \ (auto i = r; i < m; ++i) b[i] -= (2 * s) * v[i];\n        a[r][r] = -sign *\
    \ norm;\n    }\n    for (auto i = r; i-- > 0;) {\n        auto sum = b[i];\n \
    \       for (auto j = i + 1; j < r; ++j) sum -= a[i][j] * z[j];\n        z[i]\
    \ = sum / a[i][i];\n        if (!std::isfinite(z[i])) throw std::overflow_error(\"\
    least-squares solution overflows\");\n        if (z[i] != 0 && rhs_scale != 0)\
    \ {\n            int ze, be, ae;\n            const auto zm = std::frexp(z[i],\
    \ &ze), bm = std::frexp(rhs_scale, &be);\n            const auto am = std::frexp(scale,\
    \ &ae);\n            x[p[i]] = std::ldexp((zm * bm) / am, ze + be - ae);\n   \
    \     }\n        if (!std::isfinite(x[p[i]]))\n            throw std::overflow_error(\"\
    least-squares solution overflows\");\n    }\n    long double residual = 0;\n \
    \   for (auto i = r; i < m; ++i) residual = std::hypot(residual, b[i]);\n    residual\
    \ *= rhs_scale;\n    if (!std::isfinite(residual)) throw std::overflow_error(\"\
    least-squares residual overflows\");\n    return {std::move(x), r, residual};\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/LeastSquaresQR.hpp
  requiredBy:
  - tests/daily_numeric_and_rencontres.cpp
  timestamp: '2026-12-19 02:28:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/LeastSquaresQR.hpp
layout: document
title: "QR \u5206\u89E3\u306B\u3088\u308B\u6700\u5C0F\u4E8C\u4E57\u6CD5"
---

## 問題

実行列 \(A\) と実ベクトル \(b\) が与えられる。残差のノルム \(\|Ax-b\|_2\) が小さい解と、数値ランクを求める。

## API

`least_squares_qr(A,b,tol)`

列ピボットを選びながら Householder 反射で上三角化する。
列の残りのノルムが最大初期列ノルムの `tol` 倍以下なら打ち切る。
`LeastSquaresResult` の `x`、`rank`、`residual_norm` を返す。
ランク落ち・劣決定では自由なピボット座標を 0 とし、最小ノルム解は保証しない。
数値ランクへの打ち切りで元の厳密な最適化問題とは異なる場合がある。残差は直交変換から求めた近似値。
空の行列は列数 0 とみなす。非有限値・行長不一致・負または 1 以上の許容値を拒否する。

## 計算量

時間 \(O(m+n+mn\min(m,n))\)、メモリ \(O(mn+m+n)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/LeastSquaresQR.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto fit = eez::daily::least_squares_qr({ {1,0}, {1,1}, {1,2} }, {1,3,5});
    assert(fit.rank == 2 && std::abs(fit.x[1] - 2) < 1e-12L);
}
~~~
