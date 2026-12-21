---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ring_and_combinatorics.cpp
    title: tests/daily_ring_and_combinatorics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/RingCharacteristicPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RingCharacteristicPolynomial.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/RingCharacteristicPolynomial.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/RingCharacteristicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Coefficients of det(xI-A), low\
    \ degree first. Addition, subtraction and\n// multiplication in a commutative\
    \ ring suffice; no division or pivoting.\ntemplate<class T>\nstd::vector<T> ring_characteristic_polynomial(std::size_t\
    \ n, std::span<const T> a,\n                                               const\
    \ T& zero, const T& one) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()/n)\
    \ || a.size() != n*n)\n        throw std::invalid_argument(\"matrix must be square\
    \ and row-major\");\n    std::vector<T> q{one}; // Descending until the final\
    \ return.\n    for (std::size_t i = n; i-- > 0;) {\n        const std::size_t\
    \ first = i+1, m = n-first;\n        std::vector<T> moments(m, zero), v(m, zero),\
    \ w(m, zero);\n        for (std::size_t j=0; j<m; ++j) v[j] = a[(first+j)*n+i];\n\
    \        for (std::size_t k=0; k<m; ++k) {\n            for (std::size_t j=0;\
    \ j<m; ++j)\n                moments[k] = moments[k] + a[i*n+first+j]*v[j];\n\
    \            if (k+1 == m) break;\n            for (std::size_t j=0; j<m; ++j)\
    \ {\n                w[j] = zero;\n                for (std::size_t l=0; l<m;\
    \ ++l)\n                    w[j] = w[j] + a[(first+j)*n+first+l]*v[l];\n     \
    \       }\n            v.swap(w);\n        }\n        std::vector<T> p(m+2, zero);\n\
    \        p[0] = q[0];\n        for (std::size_t j=1; j<p.size(); ++j) {\n    \
    \        if (j<q.size()) p[j] = q[j];\n            p[j] = p[j] - a[i*n+i]*q[j-1];\n\
    \            for (std::size_t k=0; k+2<=j; ++k)\n                p[j] = p[j] -\
    \ moments[k]*q[j-k-2];\n        }\n        q.swap(p);\n    }\n    return std::vector<T>(q.rbegin(),\
    \ q.rend());\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RingCharacteristicPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/RingCharacteristicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Coefficients of det(xI-A), low\
    \ degree first. Addition, subtraction and\n// multiplication in a commutative\
    \ ring suffice; no division or pivoting.\ntemplate<class T>\nstd::vector<T> ring_characteristic_polynomial(std::size_t\
    \ n, std::span<const T> a,\n                                               const\
    \ T& zero, const T& one) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()/n)\
    \ || a.size() != n*n)\n        throw std::invalid_argument(\"matrix must be square\
    \ and row-major\");\n    std::vector<T> q{one}; // Descending until the final\
    \ return.\n    for (std::size_t i = n; i-- > 0;) {\n        const std::size_t\
    \ first = i+1, m = n-first;\n        std::vector<T> moments(m, zero), v(m, zero),\
    \ w(m, zero);\n        for (std::size_t j=0; j<m; ++j) v[j] = a[(first+j)*n+i];\n\
    \        for (std::size_t k=0; k<m; ++k) {\n            for (std::size_t j=0;\
    \ j<m; ++j)\n                moments[k] = moments[k] + a[i*n+first+j]*v[j];\n\
    \            if (k+1 == m) break;\n            for (std::size_t j=0; j<m; ++j)\
    \ {\n                w[j] = zero;\n                for (std::size_t l=0; l<m;\
    \ ++l)\n                    w[j] = w[j] + a[(first+j)*n+first+l]*v[l];\n     \
    \       }\n            v.swap(w);\n        }\n        std::vector<T> p(m+2, zero);\n\
    \        p[0] = q[0];\n        for (std::size_t j=1; j<p.size(); ++j) {\n    \
    \        if (j<q.size()) p[j] = q[j];\n            p[j] = p[j] - a[i*n+i]*q[j-1];\n\
    \            for (std::size_t k=0; k+2<=j; ++k)\n                p[j] = p[j] -\
    \ moments[k]*q[j-k-2];\n        }\n        q.swap(p);\n    }\n    return std::vector<T>(q.rbegin(),\
    \ q.rend());\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/RingCharacteristicPolynomial.hpp
  requiredBy:
  - tests/daily_ring_and_combinatorics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/RingCharacteristicPolynomial.hpp
layout: document
title: "\u53EF\u63DB\u74B0\u4E0A\u306E\u7279\u6027\u591A\u9805\u5F0F"
---

可換環上の正方行列 $A$ に対して、特性多項式 $\det(xI-A)$ の係数を求める。

## API

- `ring_characteristic_polynomial<T>(n,a,zero,one)`：行優先の $n\times n$ 行列を `span<const T>` で受け取り、長さ $n+1$ の係数列を低次から返す。
  配列長が $n^2$ と一致しないか、$n^2$ が `size_t` に収まらなければ `std::invalid_argument`。
- 加減乗算のみを使う。法6の剰余環など、零因子を持つ環にも適用できる。
- 空行列の結果は `[one]`。与える `zero` と `one` は係数環の加法・乗法の単位元。整数型を使う場合は、中間値が型に収まる必要がある。

## 計算量

末尾主小行列を1行1列ずつ拡張し、$rB^kc$ の列から係数を更新する。$O(n^4)$ 環演算、入力を除き $O(n)$ 追加領域。体上で速度が必要なら `Hessenberg.hpp` の $O(n^3)$ 版を参照。

~~~cpp
#include "daily/linear-algebra/RingCharacteristicPolynomial.hpp"
#include <cassert>
int main() {
    long long a[]{1,2,3,4};
    auto p = eez::daily::ring_characteristic_polynomial<long long>(2,a,0,1);
    assert(p[0] == -2 && p[1] == -5 && p[2] == 1);
}
~~~
