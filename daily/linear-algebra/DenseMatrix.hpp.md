---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
    title: "\u4E00\u69D8\u306B\u8FBA\u3092\u9078\u3093\u3067\u7AEF\u70B9\u3092\u5E73\
      \u5747\u5316\u3059\u308B\u53CD\u5FA9\u5F8C\u306E\u671F\u5F85\u5024\u5217"
  - icon: ':warning:'
    path: daily/fps/ReedSolomonDecode.hpp
    title: "\u8AA4\u308A\u3092\u542B\u3080\u6A19\u672C\u70B9\u304B\u3089\u306E\u591A\
      \u9805\u5F0F\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MinimumSpanningForestCount.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u68EE\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
  - icon: ':warning:'
    path: tests/daily_banded_and_counting.cpp
    title: tests/daily_banded_and_counting.cpp
  - icon: ':warning:'
    path: tests/daily_certificates_and_digits.cpp
    title: tests/daily_certificates_and_digits.cpp
  - icon: ':warning:'
    path: tests/daily_graph_optimal_certificates.cpp
    title: tests/daily_graph_optimal_certificates.cpp
  - icon: ':warning:'
    path: tests/daily_number_algebra.cpp
    title: tests/daily_number_algebra.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
    title: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrix.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass DenseMatrix {\n    std::size_t rows_, cols_;\n    std::vector<T> data_;\n\
    \npublic:\n    DenseMatrix(std::size_t n, std::size_t m, const T& fill = T{})\
    \ : rows_(n), cols_(m) {\n        if (m && n > data_.max_size() / m) throw std::length_error(\"\
    matrix too large\");\n        data_.assign(n * m, fill);\n    }\n    std::size_t\
    \ rows() const { return rows_; }\n    std::size_t cols() const { return cols_;\
    \ }\n    typename std::vector<T>::reference operator()(std::size_t i, std::size_t\
    \ j) {\n        assert(i < rows_ && j < cols_);\n        return data_[i * cols_\
    \ + j];\n    }\n    typename std::vector<T>::const_reference operator()(std::size_t\
    \ i, std::size_t j) const {\n        assert(i < rows_ && j < cols_);\n       \
    \ return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class T, class Add = std::plus<T>,\
    \ class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_product(const DenseMatrix<T>&\
    \ a, const DenseMatrix<T>& b,\n                              T zero = T{}, Add\
    \ add = {}, Mul mul = {}) {\n    if (a.cols() != b.rows()) throw std::invalid_argument(\"\
    matrix product dimensions\");\n    DenseMatrix<T> c(a.rows(), b.cols(), zero);\n\
    \    for (std::size_t i = 0; i < a.rows(); ++i)\n        for (std::size_t k =\
    \ 0; k < a.cols(); ++k)\n            for (std::size_t j = 0; j < b.cols(); ++j)\n\
    \                c(i, j) = add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n\
    }\n\ntemplate<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\n\
    DenseMatrix<T> matrix_power(DenseMatrix<T> a, std::uint64_t k, T zero = T{},\n\
    \                            T one = T{1}, Add add = {}, Mul mul = {}) {\n   \
    \ if (a.rows() != a.cols()) throw std::invalid_argument(\"matrix power needs square\
    \ matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(), zero);\n    for (std::size_t\
    \ i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for (; k; k >>= 1) {\n       \
    \ if (k & 1) r = matrix_product(r, a, zero, add, mul);\n        if (k > 1) a =\
    \ matrix_product(a, a, zero, add, mul);\n    }\n    return r;\n}\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass DenseMatrix {\n    std::size_t rows_, cols_;\n    std::vector<T> data_;\n\
    \npublic:\n    DenseMatrix(std::size_t n, std::size_t m, const T& fill = T{})\
    \ : rows_(n), cols_(m) {\n        if (m && n > data_.max_size() / m) throw std::length_error(\"\
    matrix too large\");\n        data_.assign(n * m, fill);\n    }\n    std::size_t\
    \ rows() const { return rows_; }\n    std::size_t cols() const { return cols_;\
    \ }\n    typename std::vector<T>::reference operator()(std::size_t i, std::size_t\
    \ j) {\n        assert(i < rows_ && j < cols_);\n        return data_[i * cols_\
    \ + j];\n    }\n    typename std::vector<T>::const_reference operator()(std::size_t\
    \ i, std::size_t j) const {\n        assert(i < rows_ && j < cols_);\n       \
    \ return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class T, class Add = std::plus<T>,\
    \ class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_product(const DenseMatrix<T>&\
    \ a, const DenseMatrix<T>& b,\n                              T zero = T{}, Add\
    \ add = {}, Mul mul = {}) {\n    if (a.cols() != b.rows()) throw std::invalid_argument(\"\
    matrix product dimensions\");\n    DenseMatrix<T> c(a.rows(), b.cols(), zero);\n\
    \    for (std::size_t i = 0; i < a.rows(); ++i)\n        for (std::size_t k =\
    \ 0; k < a.cols(); ++k)\n            for (std::size_t j = 0; j < b.cols(); ++j)\n\
    \                c(i, j) = add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n\
    }\n\ntemplate<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\n\
    DenseMatrix<T> matrix_power(DenseMatrix<T> a, std::uint64_t k, T zero = T{},\n\
    \                            T one = T{1}, Add add = {}, Mul mul = {}) {\n   \
    \ if (a.rows() != a.cols()) throw std::invalid_argument(\"matrix power needs square\
    \ matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(), zero);\n    for (std::size_t\
    \ i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for (; k; k >>= 1) {\n       \
    \ if (k & 1) r = matrix_product(r, a, zero, add, mul);\n        if (k > 1) a =\
    \ matrix_product(a, a, zero, add, mul);\n    }\n    return r;\n}\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/DenseMatrix.hpp
  requiredBy:
  - daily/fps/ReedSolomonDecode.hpp
  - daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/graph/MinimumSpanningForestCount.hpp
  - tests/daily_graph_optimal_certificates.cpp
  - tests/daily_certificates_and_digits.cpp
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  - tests/daily_banded_and_counting.cpp
  - tests/daily_number_algebra.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
  - verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  - verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
documentation_of: daily/linear-algebra/DenseMatrix.hpp
layout: document
title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
---

密行列 $A,B$ に対して積 $AB$ を求め、正方行列 $A$ と整数 $k\ge 0$ に対して累乗 $A^k$ を求める。
和・積・単位元を差し替えると、到達可能性や辺数を固定した最短路にも使える。

## API

- `DenseMatrix<T>(rows,cols,fill=T{})`：指定サイズ。添字は 0 始まりで `a(i,j)`、形状は `rows()`・`cols()`。
- `matrix_product(a,b,zero,add,mul)`：積。内側の次元が一致すること。係数の積の順序は $a_{ik}b_{kj}$。中間値も係数型に収める。
- `matrix_power(a,k,zero,one,add,mul)`：二分累乗。正方行列に対し、指数は `std::uint64_t`。$k=0$ は対角が `one`、それ以外が `zero` の行列。次元・形状が合わない入力はいずれも `std::invalid_argument`。
- 省略時は `T{}`、`T{1}`、通常の和と積を使う。差し替える場合は半環の演算・単位元を渡す。

## 計算量

$N\times K$ と $K\times M$ の積は $O(NMK)$ 回の半環演算と $O(NM)$ の出力領域。全次元が正なら時間 $O(NMK)$。$K=0$ なら `zero` で出力を埋め、$M=0$ なら半環演算はないが外側のループ $O(N+NK)$ は残る。
正方 $N$ 次の累乗は $k\ge 2$ で $O(N^3\log k)$ 演算、追加領域は $O(N^2)$。$k=0$ は単位行列の生成（入力が左辺値ならコピーも）に $O(N^2)$ 時間。$k=1$ は実装上積を1回行う。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/DenseMatrix.hpp"
int main() {
    eez::daily::DenseMatrix<int> a(2,2);
    a(0,0) = a(0,1) = a(1,0) = 1;
    assert(eez::daily::matrix_power(a, 10)(1,0) == 55);
}
~~~
