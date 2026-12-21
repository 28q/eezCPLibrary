---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/hessenberg.cpp
    title: tests/hessenberg.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
    title: verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/Hessenberg.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/Hessenberg.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct HessenbergForm {\n    std::vector<T> matrix;\
    \               // Row-major H.\n    std::optional<std::vector<T>> basis;  //\
    \ Row-major P; A*P = P*H.\n};\n\nnamespace hessenberg_detail {\ninline void validate(std::size_t\
    \ n, std::size_t count) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()\
    \ / n) || n * n != count)\n        throw std::invalid_argument(\"Hessenberg input\
    \ must be square and row-major\");\n}\n} // namespace hessenberg_detail\n\ntemplate<class\
    \ T, class Inverse>\nHessenbergForm<T> upper_hessenberg(std::size_t n, std::span<const\
    \ T> matrix,\n                                  const T& zero, const T& one, Inverse\
    \ inverse,\n                                  bool with_basis = false) {\n   \
    \ using Size = std::size_t;\n    hessenberg_detail::validate(n, matrix.size());\n\
    \    HessenbergForm<T> result{std::vector<T>(matrix.begin(), matrix.end()), std::nullopt};\n\
    \    if (with_basis) {\n        result.basis.emplace(n * n, zero);\n        for\
    \ (Size i = 0; i < n; ++i) (*result.basis)[i * n + i] = one;\n    }\n    auto&\
    \ h = result.matrix;\n    for (Size k = 1; k + 1 < n; ++k) {\n        const Size\
    \ col = k - 1;\n        Size pivot = k;\n        while (pivot < n && h[pivot *\
    \ n + col] == zero) ++pivot;\n        if (pivot == n) continue;\n        if (pivot\
    \ != k) {\n            for (Size j = 0; j < n; ++j) std::swap(h[k * n + j], h[pivot\
    \ * n + j]);\n            for (Size i = 0; i < n; ++i) std::swap(h[i * n + k],\
    \ h[i * n + pivot]);\n            if (result.basis)\n                for (Size\
    \ i = 0; i < n; ++i)\n                    std::swap((*result.basis)[i * n + k],\
    \ (*result.basis)[i * n + pivot]);\n        }\n        const T inv = inverse(h[k\
    \ * n + col]);\n        for (Size i = k + 1; i < n; ++i) {\n            if (h[i\
    \ * n + col] == zero) continue;\n            const T a = h[i * n + col] * inv;\n\
    \            for (Size j = col; j < n; ++j)\n                h[i * n + j] = h[i\
    \ * n + j] - a * h[k * n + j];\n            // Column update uses H after the\
    \ row update.\n            for (Size j = 0; j < n; ++j)\n                h[j *\
    \ n + k] = h[j * n + k] + a * h[j * n + i];\n            if (result.basis)\n \
    \               for (Size j = 0; j < n; ++j) {\n                    auto& p =\
    \ *result.basis;\n                    p[j * n + k] = p[j * n + k] + a * p[j *\
    \ n + i];\n                }\n        }\n    }\n    return result;\n}\n\ntemplate<class\
    \ T>\nstd::vector<T> hessenberg_characteristic_polynomial(\n    std::size_t n,\
    \ std::span<const T> h, const T& zero, const T& one) {\n    using Size = std::size_t;\n\
    \    hessenberg_detail::validate(n, h.size());\n    for (Size i = 2; i < n; ++i)\n\
    \        for (Size j = 0; j + 1 < i; ++j)\n            if (!(h[i * n + j] == zero))\
    \ throw std::invalid_argument(\"matrix is not upper Hessenberg\");\n    std::vector<std::vector<T>>\
    \ q;\n    q.reserve(n + 1);\n    q.push_back({one});\n    for (Size i = 0; i <\
    \ n; ++i) {\n        auto& p = q.emplace_back(i + 2, zero);\n        const T diag\
    \ = h[i * n + i];\n        for (Size j = 0; j <= i; ++j) {\n            p[j] =\
    \ p[j] - diag * q[i][j];\n            p[j + 1] = p[j + 1] + q[i][j];\n       \
    \ }\n        T sub = one;\n        for (Size j = i; j-- > 0;) {\n            sub\
    \ = sub * h[(j + 1) * n + j];\n            if (sub == zero) break;\n         \
    \   const T scale = sub * h[j * n + i];\n            if (scale == zero) continue;\n\
    \            for (Size k = 0; k <= j; ++k) p[k] = p[k] - scale * q[j][k];\n  \
    \      }\n    }\n    return std::move(q.back());\n}\n\ntemplate<class T, class\
    \ Inverse>\nstd::vector<T> characteristic_polynomial(std::size_t n, std::span<const\
    \ T> matrix,\n                                         const T& zero, const T&\
    \ one, Inverse inverse) {\n    const auto h = upper_hessenberg<T>(n, matrix, zero,\
    \ one, std::move(inverse));\n    return hessenberg_characteristic_polynomial<T>(n,\
    \ h.matrix, zero, one);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/Hessenberg.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct HessenbergForm {\n    std::vector<T> matrix;\
    \               // Row-major H.\n    std::optional<std::vector<T>> basis;  //\
    \ Row-major P; A*P = P*H.\n};\n\nnamespace hessenberg_detail {\ninline void validate(std::size_t\
    \ n, std::size_t count) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()\
    \ / n) || n * n != count)\n        throw std::invalid_argument(\"Hessenberg input\
    \ must be square and row-major\");\n}\n} // namespace hessenberg_detail\n\ntemplate<class\
    \ T, class Inverse>\nHessenbergForm<T> upper_hessenberg(std::size_t n, std::span<const\
    \ T> matrix,\n                                  const T& zero, const T& one, Inverse\
    \ inverse,\n                                  bool with_basis = false) {\n   \
    \ using Size = std::size_t;\n    hessenberg_detail::validate(n, matrix.size());\n\
    \    HessenbergForm<T> result{std::vector<T>(matrix.begin(), matrix.end()), std::nullopt};\n\
    \    if (with_basis) {\n        result.basis.emplace(n * n, zero);\n        for\
    \ (Size i = 0; i < n; ++i) (*result.basis)[i * n + i] = one;\n    }\n    auto&\
    \ h = result.matrix;\n    for (Size k = 1; k + 1 < n; ++k) {\n        const Size\
    \ col = k - 1;\n        Size pivot = k;\n        while (pivot < n && h[pivot *\
    \ n + col] == zero) ++pivot;\n        if (pivot == n) continue;\n        if (pivot\
    \ != k) {\n            for (Size j = 0; j < n; ++j) std::swap(h[k * n + j], h[pivot\
    \ * n + j]);\n            for (Size i = 0; i < n; ++i) std::swap(h[i * n + k],\
    \ h[i * n + pivot]);\n            if (result.basis)\n                for (Size\
    \ i = 0; i < n; ++i)\n                    std::swap((*result.basis)[i * n + k],\
    \ (*result.basis)[i * n + pivot]);\n        }\n        const T inv = inverse(h[k\
    \ * n + col]);\n        for (Size i = k + 1; i < n; ++i) {\n            if (h[i\
    \ * n + col] == zero) continue;\n            const T a = h[i * n + col] * inv;\n\
    \            for (Size j = col; j < n; ++j)\n                h[i * n + j] = h[i\
    \ * n + j] - a * h[k * n + j];\n            // Column update uses H after the\
    \ row update.\n            for (Size j = 0; j < n; ++j)\n                h[j *\
    \ n + k] = h[j * n + k] + a * h[j * n + i];\n            if (result.basis)\n \
    \               for (Size j = 0; j < n; ++j) {\n                    auto& p =\
    \ *result.basis;\n                    p[j * n + k] = p[j * n + k] + a * p[j *\
    \ n + i];\n                }\n        }\n    }\n    return result;\n}\n\ntemplate<class\
    \ T>\nstd::vector<T> hessenberg_characteristic_polynomial(\n    std::size_t n,\
    \ std::span<const T> h, const T& zero, const T& one) {\n    using Size = std::size_t;\n\
    \    hessenberg_detail::validate(n, h.size());\n    for (Size i = 2; i < n; ++i)\n\
    \        for (Size j = 0; j + 1 < i; ++j)\n            if (!(h[i * n + j] == zero))\
    \ throw std::invalid_argument(\"matrix is not upper Hessenberg\");\n    std::vector<std::vector<T>>\
    \ q;\n    q.reserve(n + 1);\n    q.push_back({one});\n    for (Size i = 0; i <\
    \ n; ++i) {\n        auto& p = q.emplace_back(i + 2, zero);\n        const T diag\
    \ = h[i * n + i];\n        for (Size j = 0; j <= i; ++j) {\n            p[j] =\
    \ p[j] - diag * q[i][j];\n            p[j + 1] = p[j + 1] + q[i][j];\n       \
    \ }\n        T sub = one;\n        for (Size j = i; j-- > 0;) {\n            sub\
    \ = sub * h[(j + 1) * n + j];\n            if (sub == zero) break;\n         \
    \   const T scale = sub * h[j * n + i];\n            if (scale == zero) continue;\n\
    \            for (Size k = 0; k <= j; ++k) p[k] = p[k] - scale * q[j][k];\n  \
    \      }\n    }\n    return std::move(q.back());\n}\n\ntemplate<class T, class\
    \ Inverse>\nstd::vector<T> characteristic_polynomial(std::size_t n, std::span<const\
    \ T> matrix,\n                                         const T& zero, const T&\
    \ one, Inverse inverse) {\n    const auto h = upper_hessenberg<T>(n, matrix, zero,\
    \ one, std::move(inverse));\n    return hessenberg_characteristic_polynomial<T>(n,\
    \ h.matrix, zero, one);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/Hessenberg.hpp
  requiredBy:
  - tests/hessenberg.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
documentation_of: daily/linear-algebra/Hessenberg.hpp
layout: document
title: "\u4E0A\u30D8\u30C3\u30BB\u30F3\u30D9\u30EB\u30B0\u76F8\u4F3C\u5909\u63DB\u3068\
  \u7279\u6027\u591A\u9805\u5F0F"
---

体上の正方行列を上ヘッセンベルグ行列（第1下対角線より下がゼロ）へ相似変換します。
上ヘッセンベルグ行列が既にある場合は、可換環上でも除算なしで特性多項式を計算できます。

## API

`eez::daily` 名前空間にあります。全ての行列は n×n、行優先の `std::span<const T>` で渡します。

- `upper_hessenberg<T>(n, a, zero, one, inverse, with_basis=false)`：
  体上で a に相似な H を `matrix` に返します。 `with_basis=true` の場合は
  `A*P=P*H` を満たす可逆な行列 P も `basis` に返します。
  `inverse(x)` は非ゼロ元 x の逆元を返してください。
- `hessenberg_characteristic_polynomial<T>(n, h, zero, one)`：
  既に上ヘッセンベルグ形の行列に対し、`det(XI-H)` の係数を定数項から最高次まで返します。
  除算は行わず、合成数を法とする環や零因子のある可換環でも利用できます。
- `characteristic_polynomial<T>(n, a, zero, one, inverse)`：
  体上の一般の行列の特性多項式を返します。内部で相似変換を行い、P は作りません。

空行列の特性多項式は `{one}` です。行列長が n² と一致しない場合や、
上ヘッセンベルグ専用 API に形が合わない行列を渡した場合は `std::invalid_argument` です。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/linear-algebra/Hessenberg.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::ntt998::mint;
    const std::vector<mint> a{1, 2, 3, 4};
    const auto p = eez::daily::characteristic_polynomial<mint>(2, a, 0, 1,
        [](mint x) { return x.inv(); });
    assert((p == std::vector<mint>{-2, -5, 1}));
}
```

## アルゴリズムと計算量

行交換・行基本変形を行うたび、右から逆変換に相当する列操作を行うため、特性多項式を保ちます。
上ヘッセンベルグ形では、左上の主小行列の特性多項式を小さい順に作ります。
最後の列の各成分と第1下対角線上の連続積に対応する項を順に足し引きして、
次のサイズの多項式に更新します。

各処理は O(n³) 体／環演算、O(n²) メモリです。P の保存と更新は必要な場合だけ行います。

参考：[Rehman・Ipsen, La Budde's Method for Computing Characteristic Polynomials](https://arxiv.org/abs/1104.3769)。
検証：[Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial)。
