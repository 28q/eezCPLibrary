---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/CyclicSeries.hpp
    title: "\u5DE1\u56DE\u7573\u307F\u8FBC\u307F\u30FB\u5270\u4F59\u5225\u306E\u500B\
      \u6570\u30FB\u7D2F\u4E57\u3068\u7B49\u6BD4\u548C"
  - icon: ':warning:'
    path: daily/fps/PolynomialSamples.hpp
    title: "\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\u304B\u3089\u306E\u7B49\u6BD4\u91CD\
      \u307F\u4ED8\u304D\u533A\u9593\u548C\u30FB\u524D\u9032\u5DEE\u5206\u30FB\u96E2\
      \u6563\u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/daily_fps_steps.cpp
    title: tests/daily_fps_steps.cpp
  - icon: ':warning:'
    path: tests/geometric_polynomial.cpp
    title: tests/geometric_polynomial.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-multipoint-evaluation-on-geometric-sequence.test.cpp
    title: verify/verify-yosupo-fps/yosupo-multipoint-evaluation-on-geometric-sequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-polynomial-interpolation-on-geometric-sequence.test.cpp
    title: verify/verify-yosupo-fps/yosupo-polynomial-interpolation-on-geometric-sequence.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/GeometricPolynomial.hpp
  bundledCode: "#line 2 \"daily/fps/GeometricPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace geometric_polynomial_detail\
    \ {\nusing Size = std::size_t;\n\ntemplate<class T, class Inverse>\nT unit(const\
    \ T& x, Inverse& inverse) {\n    const auto r = inverse(x);\n    if (!r) throw\
    \ std::invalid_argument(\"geometric polynomial needs an invertible coefficient\"\
    );\n    return *r;\n}\n\ninline Size sum_minus_one(Size a, Size b) {\n    if (a\
    \ > std::numeric_limits<Size>::max() - (b - 1))\n        throw std::length_error(\"\
    geometric polynomial convolution is too large\");\n    return a + (b - 1);\n}\n\
    \ntemplate<class T, class Convolve>\nstd::vector<T> checked_convolution(std::span<const\
    \ T> a, std::span<const T> b,\n                                   Convolve& convolve)\
    \ {\n    const Size size = sum_minus_one(a.size(), b.size());\n    std::vector<T>\
    \ result = convolve(a, b);\n    if (result.size() != size) throw std::invalid_argument(\"\
    wrong geometric convolution length\");\n    return result;\n}\n\ntemplate<class\
    \ T>\nT horner(std::span<const T> f, const T& x, T zero) {\n    for (Size i =\
    \ f.size(); i-- > 0;) zero = zero * x + f[i];\n    return zero;\n}\n\n// T(i+j)\
    \ - T(i) - T(j) = ij, with T(i)=i(i-1)/2.\ntemplate<class T, class Convolve>\n\
    std::vector<T> chirp(std::span<const T> f, const T& a, const T& r, const T& inv_r,\n\
    \                     Size count, const T& zero, const T& one, Convolve& convolve)\
    \ {\n    const Size n = f.size();\n    const Size len = sum_minus_one(n, count);\n\
    \    (void)sum_minus_one(n, len);\n    std::vector<T> x(n, zero), y(len, zero);\n\
    \    T p = one, step = a;\n    for (Size i = 0; i < n; ++i) {\n        x[n - 1\
    \ - i] = f[i] * p;\n        p = p * step;\n        step = step * inv_r;\n    }\n\
    \    p = step = one;\n    for (Size i = 0; i < len; ++i) {\n        y[i] = p;\n\
    \        p = p * step;\n        step = step * r;\n    }\n    const auto c = checked_convolution<T>(x,\
    \ y, convolve);\n    std::vector<T> out(count, zero);\n    p = step = one;\n \
    \   for (Size j = 0; j < count; ++j) {\n        out[j] = c[n - 1 + j] * p;\n \
    \       p = p * step;\n        step = step * inv_r;\n    }\n    return out;\n\
    }\n} // namespace geometric_polynomial_detail\n\ntemplate<class T, class Convolve,\
    \ class Inverse>\nstd::vector<T> geometric_evaluate(std::span<const T> f, const\
    \ T& a, const T& r,\n                                  std::size_t count, const\
    \ T& zero, const T& one,\n                                  Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    if\
    \ (!count) return {};\n    if (f.empty()) return std::vector<T>(count, zero);\n\
    \    if (f.size() == 1 || a == zero) return std::vector<T>(count, f[0]);\n   \
    \ if (r == one || count == 1) return std::vector<T>(count, horner(f, a, zero));\n\
    \    if (r == zero) {\n        std::vector<T> result(count, f[0]);\n        result[0]\
    \ = horner(f, a, zero);\n        return result;\n    }\n    const T inv_r = unit(r,\
    \ inverse);\n    return chirp(f, a, r, inv_r, count, zero, one, convolve);\n}\n\
    \ntemplate<class T, class Convolve, class Inverse>\nstd::vector<T> geometric_interpolate(std::span<const\
    \ T> values, const T& a, const T& r,\n                                     const\
    \ T& zero, const T& one,\n                                     Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    const\
    \ Size n = values.size();\n    if (!n) return {};\n    if (n == 1) return {values[0]};\n\
    \    const T inv_a = unit(a, inverse);\n    if (r == zero) {\n        if (n !=\
    \ 2) throw std::invalid_argument(\"geometric interpolation repeats the zero point\"\
    );\n        return {values[1], (values[0] - values[1]) * inv_a};\n    }\n    const\
    \ T inv_r = unit(r, inverse);\n    const Size nt = sum_minus_one(n, 2);\n    const\
    \ Size twice = sum_minus_one(n, n);\n    (void)sum_minus_one(n, twice);\n    std::vector<T>\
    \ d(nt, one), inv_d(n, one), triangular(nt, one), factors(nt, one);\n    T p =\
    \ r, step = one;\n    for (Size j = 1; j <= n; ++j) {\n        factors[j] = one\
    \ - p;\n        d[j] = d[j - 1] * factors[j];\n        triangular[j] = triangular[j\
    \ - 1] * step;\n        p = p * r;\n        step = step * r;\n    }\n    // D[n]\
    \ may vanish even when all interpolation points are distinct.\n    inv_d[n - 1]\
    \ = unit(d[n - 1], inverse);\n    for (Size j = n - 1; j > 0; --j) inv_d[j - 1]\
    \ = inv_d[j] * factors[j];\n\n    // P = product_j (X - r^j); only nonconstant\
    \ coefficients are needed.\n    std::vector<T> poly(n, one);\n    for (Size k\
    \ = 1; k < n; ++k) {\n        const T c = triangular[n - k] * d[n] * inv_d[k]\
    \ * inv_d[n - k];\n        poly[k - 1] = (n - k) % 2 ? zero - c : c;\n    }\n\
    \    std::vector<T> w(n, zero);\n    p = step = one;\n    for (Size j = 0; j <\
    \ n - 2; ++j) step = step * inv_r;\n    for (Size i = 0; i < n; ++i) {\n     \
    \   const T c = values[i] * p * inv_d[i] * inv_d[n - 1 - i];\n        w[i] = i\
    \ % 2 ? zero - c : c;\n        p = p * step;\n        step = step * r;\n    }\n\
    \    auto s = chirp<T>(w, one, r, inv_r, n, zero, one, convolve);\n    std::reverse(s.begin(),\
    \ s.end());\n    const auto c = checked_convolution<T>(poly, s, convolve);\n \
    \   p = one;\n    for (Size k = 0; k < n; ++k) {\n        w[k] = c[n - 1 + k]\
    \ * p;\n        p = p * inv_a;\n    }\n    return w;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/GeometricPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace geometric_polynomial_detail\
    \ {\nusing Size = std::size_t;\n\ntemplate<class T, class Inverse>\nT unit(const\
    \ T& x, Inverse& inverse) {\n    const auto r = inverse(x);\n    if (!r) throw\
    \ std::invalid_argument(\"geometric polynomial needs an invertible coefficient\"\
    );\n    return *r;\n}\n\ninline Size sum_minus_one(Size a, Size b) {\n    if (a\
    \ > std::numeric_limits<Size>::max() - (b - 1))\n        throw std::length_error(\"\
    geometric polynomial convolution is too large\");\n    return a + (b - 1);\n}\n\
    \ntemplate<class T, class Convolve>\nstd::vector<T> checked_convolution(std::span<const\
    \ T> a, std::span<const T> b,\n                                   Convolve& convolve)\
    \ {\n    const Size size = sum_minus_one(a.size(), b.size());\n    std::vector<T>\
    \ result = convolve(a, b);\n    if (result.size() != size) throw std::invalid_argument(\"\
    wrong geometric convolution length\");\n    return result;\n}\n\ntemplate<class\
    \ T>\nT horner(std::span<const T> f, const T& x, T zero) {\n    for (Size i =\
    \ f.size(); i-- > 0;) zero = zero * x + f[i];\n    return zero;\n}\n\n// T(i+j)\
    \ - T(i) - T(j) = ij, with T(i)=i(i-1)/2.\ntemplate<class T, class Convolve>\n\
    std::vector<T> chirp(std::span<const T> f, const T& a, const T& r, const T& inv_r,\n\
    \                     Size count, const T& zero, const T& one, Convolve& convolve)\
    \ {\n    const Size n = f.size();\n    const Size len = sum_minus_one(n, count);\n\
    \    (void)sum_minus_one(n, len);\n    std::vector<T> x(n, zero), y(len, zero);\n\
    \    T p = one, step = a;\n    for (Size i = 0; i < n; ++i) {\n        x[n - 1\
    \ - i] = f[i] * p;\n        p = p * step;\n        step = step * inv_r;\n    }\n\
    \    p = step = one;\n    for (Size i = 0; i < len; ++i) {\n        y[i] = p;\n\
    \        p = p * step;\n        step = step * r;\n    }\n    const auto c = checked_convolution<T>(x,\
    \ y, convolve);\n    std::vector<T> out(count, zero);\n    p = step = one;\n \
    \   for (Size j = 0; j < count; ++j) {\n        out[j] = c[n - 1 + j] * p;\n \
    \       p = p * step;\n        step = step * inv_r;\n    }\n    return out;\n\
    }\n} // namespace geometric_polynomial_detail\n\ntemplate<class T, class Convolve,\
    \ class Inverse>\nstd::vector<T> geometric_evaluate(std::span<const T> f, const\
    \ T& a, const T& r,\n                                  std::size_t count, const\
    \ T& zero, const T& one,\n                                  Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    if\
    \ (!count) return {};\n    if (f.empty()) return std::vector<T>(count, zero);\n\
    \    if (f.size() == 1 || a == zero) return std::vector<T>(count, f[0]);\n   \
    \ if (r == one || count == 1) return std::vector<T>(count, horner(f, a, zero));\n\
    \    if (r == zero) {\n        std::vector<T> result(count, f[0]);\n        result[0]\
    \ = horner(f, a, zero);\n        return result;\n    }\n    const T inv_r = unit(r,\
    \ inverse);\n    return chirp(f, a, r, inv_r, count, zero, one, convolve);\n}\n\
    \ntemplate<class T, class Convolve, class Inverse>\nstd::vector<T> geometric_interpolate(std::span<const\
    \ T> values, const T& a, const T& r,\n                                     const\
    \ T& zero, const T& one,\n                                     Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    const\
    \ Size n = values.size();\n    if (!n) return {};\n    if (n == 1) return {values[0]};\n\
    \    const T inv_a = unit(a, inverse);\n    if (r == zero) {\n        if (n !=\
    \ 2) throw std::invalid_argument(\"geometric interpolation repeats the zero point\"\
    );\n        return {values[1], (values[0] - values[1]) * inv_a};\n    }\n    const\
    \ T inv_r = unit(r, inverse);\n    const Size nt = sum_minus_one(n, 2);\n    const\
    \ Size twice = sum_minus_one(n, n);\n    (void)sum_minus_one(n, twice);\n    std::vector<T>\
    \ d(nt, one), inv_d(n, one), triangular(nt, one), factors(nt, one);\n    T p =\
    \ r, step = one;\n    for (Size j = 1; j <= n; ++j) {\n        factors[j] = one\
    \ - p;\n        d[j] = d[j - 1] * factors[j];\n        triangular[j] = triangular[j\
    \ - 1] * step;\n        p = p * r;\n        step = step * r;\n    }\n    // D[n]\
    \ may vanish even when all interpolation points are distinct.\n    inv_d[n - 1]\
    \ = unit(d[n - 1], inverse);\n    for (Size j = n - 1; j > 0; --j) inv_d[j - 1]\
    \ = inv_d[j] * factors[j];\n\n    // P = product_j (X - r^j); only nonconstant\
    \ coefficients are needed.\n    std::vector<T> poly(n, one);\n    for (Size k\
    \ = 1; k < n; ++k) {\n        const T c = triangular[n - k] * d[n] * inv_d[k]\
    \ * inv_d[n - k];\n        poly[k - 1] = (n - k) % 2 ? zero - c : c;\n    }\n\
    \    std::vector<T> w(n, zero);\n    p = step = one;\n    for (Size j = 0; j <\
    \ n - 2; ++j) step = step * inv_r;\n    for (Size i = 0; i < n; ++i) {\n     \
    \   const T c = values[i] * p * inv_d[i] * inv_d[n - 1 - i];\n        w[i] = i\
    \ % 2 ? zero - c : c;\n        p = p * step;\n        step = step * r;\n    }\n\
    \    auto s = chirp<T>(w, one, r, inv_r, n, zero, one, convolve);\n    std::reverse(s.begin(),\
    \ s.end());\n    const auto c = checked_convolution<T>(poly, s, convolve);\n \
    \   p = one;\n    for (Size k = 0; k < n; ++k) {\n        w[k] = c[n - 1 + k]\
    \ * p;\n        p = p * inv_a;\n    }\n    return w;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/GeometricPolynomial.hpp
  requiredBy:
  - tests/daily_fps_steps.cpp
  - tests/geometric_polynomial.cpp
  - daily/fps/PolynomialSamples.hpp
  - daily/fps/CyclicSeries.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-polynomial-interpolation-on-geometric-sequence.test.cpp
  - verify/verify-yosupo-fps/yosupo-multipoint-evaluation-on-geometric-sequence.test.cpp
documentation_of: daily/fps/GeometricPolynomial.hpp
layout: document
title: "\u7B49\u6BD4\u6570\u5217\u4E0A\u306E\u591A\u70B9\u8A55\u4FA1\u3068\u591A\u9805\
  \u5F0F\u88DC\u9593"
---

## 問題

多項式と等比数列 $a,ar,ar^2,\ldots$ に対して各点の値を求める。逆に、各点での値に対して多項式の係数を復元する。
係数は定数項から始まる昇順です。一般の多点評価と異なり、点列の等比性を使って畳み込みだけに帰着します。

## API

`eez::daily` 名前空間にあります。係数は可換環の要素で、`+`、`-`、`*`、等値比較が必要です。
`zero`、`one` は加法・乗法の単位元です。
`convolve(a,b)` は2つの係数 span の積を、末尾のゼロを含めて
`a.size()+b.size()-1` 個返してください。 `inverse(x)` は逆元を
`std::optional<T>` で返し、単元でなければ `std::nullopt` を返します。

- `geometric_evaluate<T>(coefficients, a, r, count, zero, one, convolve, inverse)`：
  点の順に count 個の評価値を返します。空の係数列はゼロ多項式です。
  r は原則として単元ですが、r=0・r=1・a=0・評価点が高々1個・定数多項式の場合は逆元不要です。
  r=0 では、最初は `a`、それ以降は0で評価します。評価では点の重複は問題ありません。
- `geometric_interpolate<T>(values, a, r, zero, one, convolve, inverse)`：
  n 個の評価値から次数 n 未満の多項式を復元し、n 個の係数を返します。
  n≥2 では a が単元であり、通常は r と全ての `1-r^j`（`1 <= j < n`）も単元である必要があります。
  例外として r=0、n=2 は有効です。n=0,1 では逆元は不要です。
  どちらの関数も、逆元のコールバックが必要な値に `nullopt` を返すか、畳み込みの戻り長が違えば `std::invalid_argument`。
  畳み込みサイズの計算が表現範囲を超えると `std::length_error`。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/GeometricPolynomial.hpp"
#include <cassert>
#include <optional>
#include <vector>

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    const auto inverse = [](mint x) -> std::optional<mint> {
        if (x == 0) return std::nullopt;
        return x.inv();
    };
    const std::vector<mint> f{1, 2, 3};
    const auto y = geometric_evaluate<mint>(f, 1, 2, 3, 0, 1, ntt998::convolution, inverse);
    assert((y == std::vector<mint>{6, 17, 57}));
    assert(geometric_interpolate<mint>(y, 1, 2, 0, 1, ntt998::convolution, inverse) == f);
}
```

## 計算量

畳み込みのコストを M とすると、係数 n 個を m 点で評価する時間は O(M(n+m))、
n 点からの補間は O(M(n)) です。畳み込みの作業領域を除くメモリはそれぞれ O(n+m)、O(n) です。
通常の評価では長さ `2n+m-2` の畳み込み出力を1回、補間では `3n-2` と `2n-1` を1回ずつ作ります。
例えば `daily/convolution/ntt998.hpp` を使う場合は、自前の最大出力長（2の23乗）以内に収めてください。

評価は三角数 T の恒等式 `T(i+j)-T(i)-T(j)=i*j` を用います。
補間では根の積と各点での導関数から重みを求め、評価と畳み込みで係数へ戻します。
逆元が必要なのは `D[n-1] = product(1-r^j, 1<=j<n)` までです。
r の位数が n で `1-r^n=0` でも補間できます。

検証：[等比多点評価](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence)、
[等比多項式補間](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence)。
