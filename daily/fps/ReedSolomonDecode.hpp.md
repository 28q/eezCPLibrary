---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_certificates_and_digits.cpp
    title: tests/daily_certificates_and_digits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/ReedSolomonDecode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ReedSolomonDecode.hpp
  bundledCode: "#line 2 \"daily/fps/ReedSolomonDecode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ReedSolomonDecode.hpp.html\n\
    #line 2 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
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
    \ eez::daily\n#line 5 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <algorithm>\n#line 7 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <limits>\n#include <optional>\n#line 10 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n#include <utility>\n#line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct FieldReduction {\n    DenseMatrix<T>\
    \ matrix;\n    std::vector<std::size_t> pivots;\n    std::optional<T> determinant;\
    \  // Present iff the coefficient block is square.\n};\n\ntemplate<class T>\n\
    FieldReduction<T> field_rref(DenseMatrix<T> a, std::size_t variables) {\n    if\
    \ (variables > a.cols()) throw std::invalid_argument(\"invalid coefficient width\"\
    );\n    std::vector<std::size_t> pivots;\n    T det{1};\n    for (std::size_t\
    \ c = 0; c < variables && pivots.size() < a.rows(); ++c) {\n        const auto\
    \ r = pivots.size();\n        auto p = r;\n        while (p < a.rows() && a(p,\
    \ c) == T{}) ++p;\n        if (p == a.rows()) continue;\n        if (p != r) {\n\
    \            for (std::size_t j = c; j < a.cols(); ++j) std::swap(a(p, j), a(r,\
    \ j));\n            det = T{} - det;\n        }\n        const T d = a(r, c),\
    \ inv = T{1} / d;\n        det = det * d;\n        for (std::size_t j = c; j <\
    \ a.cols(); ++j) a(r, j) = a(r, j) * inv;\n        for (std::size_t i = 0; i <\
    \ a.rows(); ++i) {\n            if (i == r || a(i, c) == T{}) continue;\n    \
    \        const T f = a(i, c);\n            for (std::size_t j = c; j < a.cols();\
    \ ++j) a(i, j) = a(i, j) - f * a(r, j);\n        }\n        pivots.push_back(c);\n\
    \    }\n    std::optional<T> determinant;\n    if (a.rows() == variables) determinant\
    \ = pivots.size() == variables ? det : T{};\n    return {std::move(a), std::move(pivots),\
    \ determinant};\n}\n\ntemplate<class T>\nFieldReduction<T> field_rref(DenseMatrix<T>\
    \ a) {\n    auto cols = a.cols();\n    return field_rref(std::move(a), cols);\n\
    }\n\ntemplate<class T>\nstruct FieldSolutions {\n    std::vector<T> particular;\n\
    \    std::vector<std::vector<T>> nullspace;\n};\n\ntemplate<class T>\nstd::optional<FieldSolutions<T>>\
    \ field_solve(const DenseMatrix<T>& a, const std::vector<T>& b) {\n    if (b.size()\
    \ != a.rows()) throw std::invalid_argument(\"right-hand side size\");\n    const\
    \ auto m = a.cols();\n    if (m == std::numeric_limits<std::size_t>::max()) throw\
    \ std::length_error(\"matrix too wide\");\n    DenseMatrix<T> aug(a.rows(), m\
    \ + 1);\n    for (std::size_t i = 0; i < a.rows(); ++i) {\n        for (std::size_t\
    \ j = 0; j < m; ++j) aug(i, j) = a(i, j);\n        aug(i, m) = b[i];\n    }\n\
    \    auto r = field_rref(std::move(aug), m);\n    const auto rank = r.pivots.size();\n\
    \    for (std::size_t i = rank; i < a.rows(); ++i)\n        if (r.matrix(i, m)\
    \ != T{}) return std::nullopt;\n    FieldSolutions<T> s;\n    s.particular.resize(m);\n\
    \    for (std::size_t i = 0; i < rank; ++i) s.particular[r.pivots[i]] = r.matrix(i,\
    \ m);\n    for (std::size_t j = 0, i = 0; j < m; ++j) {\n        if (i < rank\
    \ && r.pivots[i] == j) { ++i; continue; }\n        auto& v = s.nullspace.emplace_back(m);\n\
    \        v[j] = T{1};\n        for (std::size_t p = 0; p < rank; ++p) v[r.pivots[p]]\
    \ = T{} - r.matrix(p, j);\n    }\n    return s;\n}\n\ntemplate<class T>\nstd::optional<DenseMatrix<T>>\
    \ field_inverse(const DenseMatrix<T>& a) {\n    const auto n = a.rows();\n   \
    \ if (n != a.cols()) throw std::invalid_argument(\"inverse needs square matrix\"\
    );\n    if (n > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error(\"\
    matrix too wide\");\n    DenseMatrix<T> aug(n, n * 2);\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        for (std::size_t j = 0; j < n; ++j) aug(i, j) =\
    \ a(i, j);\n        aug(i, i + n) = T{1};\n    }\n    auto r = field_rref(std::move(aug),\
    \ n);\n    if (r.pivots.size() != n) return std::nullopt;\n    DenseMatrix<T>\
    \ inv(n, n);\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < n; ++j) inv(i, j) = r.matrix(i, j + n);\n    return inv;\n}\n\n}\
    \  // namespace eez::daily\n#line 6 \"daily/fps/ReedSolomonDecode.hpp\"\n#include\
    \ <span>\n#line 10 \"daily/fps/ReedSolomonDecode.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct ReedSolomonDecoded {\n    std::vector<F> coefficients;\n\
    \    std::vector<std::size_t> errors;\n};\n\n// Recover a degree < k polynomial\
    \ from >= k+2e samples with <= e errors.\ntemplate<class F>\nstd::optional<ReedSolomonDecoded<F>>\
    \ reed_solomon_decode(std::span<const F> x,\n    std::span<const F> y,std::size_t\
    \ k,std::size_t e) {\n    const auto n=x.size();\n    if(y.size()!=n || !k ||\
    \ k>n || e>(n-k)/2)\n        throw std::invalid_argument(\"invalid Reed-Solomon\
    \ decode dimensions\");\n    for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<i;++j)\n\
    \        if(x[i]==x[j]) throw std::invalid_argument(\"duplicate Reed-Solomon evaluation\
    \ point\");\n    const auto qsize=k+e,vars=qsize+e;\n    if(vars>=std::vector<F>().max_size())\n\
    \        throw std::length_error(\"Reed-Solomon system too large\");\n    DenseMatrix<F>\
    \ a(n,vars+1);\n    const F zero{0},one{1};\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        auto p=one;\n        for(std::size_t j=0;j<qsize;++j) {\n       \
    \     a(i,j)=p;\n            if(j<e) a(i,qsize+j)=zero-y[i]*p;\n            if(j==e)\
    \ a(i,vars)=y[i]*p;\n            p=p*x[i];\n        }\n    }\n    const auto reduced=field_rref(std::move(a),vars);\n\
    \    const auto r=reduced.pivots.size();\n    for(auto i=r;i<n;++i) if(!(reduced.matrix(i,vars)==zero))\
    \ return std::nullopt;\n    std::vector<F> q(qsize,zero),locator(e+1,zero);\n\
    \    locator[e]=one;\n    for(std::size_t i=0;i<r;++i) {\n        const auto j=reduced.pivots[i];\n\
    \        const auto v=reduced.matrix(i,vars);\n        if(j<qsize) q[j]=v;\n \
    \       else locator[j-qsize]=v;\n    }\n    ReedSolomonDecoded<F> out{std::vector<F>(k,zero),{}};\n\
    \    for(auto i=k;i-- >0;) {\n        const auto t=q[e+i];\n        out.coefficients[i]=t;\n\
    \        for(std::size_t j=0;j<e;++j) q[i+j]=q[i+j]-t*locator[j];\n    }\n   \
    \ for(std::size_t j=0;j<e;++j) if(!(q[j]==zero)) return std::nullopt;\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        F v{0};\n        for(auto j=k;j-- >0;) v=v*x[i]+out.coefficients[j];\n\
    \        if(!(v==y[i])) {\n            out.errors.push_back(i);\n            if(out.errors.size()>e)\
    \ return std::nullopt;\n        }\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ReedSolomonDecode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/ReedSolomonDecode.hpp.html\n#include\
    \ \"../linear-algebra/FieldLinearSystem.hpp\"\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class F>\nstruct ReedSolomonDecoded {\n \
    \   std::vector<F> coefficients;\n    std::vector<std::size_t> errors;\n};\n\n\
    // Recover a degree < k polynomial from >= k+2e samples with <= e errors.\ntemplate<class\
    \ F>\nstd::optional<ReedSolomonDecoded<F>> reed_solomon_decode(std::span<const\
    \ F> x,\n    std::span<const F> y,std::size_t k,std::size_t e) {\n    const auto\
    \ n=x.size();\n    if(y.size()!=n || !k || k>n || e>(n-k)/2)\n        throw std::invalid_argument(\"\
    invalid Reed-Solomon decode dimensions\");\n    for(std::size_t i=0;i<n;++i) for(std::size_t\
    \ j=0;j<i;++j)\n        if(x[i]==x[j]) throw std::invalid_argument(\"duplicate\
    \ Reed-Solomon evaluation point\");\n    const auto qsize=k+e,vars=qsize+e;\n\
    \    if(vars>=std::vector<F>().max_size())\n        throw std::length_error(\"\
    Reed-Solomon system too large\");\n    DenseMatrix<F> a(n,vars+1);\n    const\
    \ F zero{0},one{1};\n    for(std::size_t i=0;i<n;++i) {\n        auto p=one;\n\
    \        for(std::size_t j=0;j<qsize;++j) {\n            a(i,j)=p;\n         \
    \   if(j<e) a(i,qsize+j)=zero-y[i]*p;\n            if(j==e) a(i,vars)=y[i]*p;\n\
    \            p=p*x[i];\n        }\n    }\n    const auto reduced=field_rref(std::move(a),vars);\n\
    \    const auto r=reduced.pivots.size();\n    for(auto i=r;i<n;++i) if(!(reduced.matrix(i,vars)==zero))\
    \ return std::nullopt;\n    std::vector<F> q(qsize,zero),locator(e+1,zero);\n\
    \    locator[e]=one;\n    for(std::size_t i=0;i<r;++i) {\n        const auto j=reduced.pivots[i];\n\
    \        const auto v=reduced.matrix(i,vars);\n        if(j<qsize) q[j]=v;\n \
    \       else locator[j-qsize]=v;\n    }\n    ReedSolomonDecoded<F> out{std::vector<F>(k,zero),{}};\n\
    \    for(auto i=k;i-- >0;) {\n        const auto t=q[e+i];\n        out.coefficients[i]=t;\n\
    \        for(std::size_t j=0;j<e;++j) q[i+j]=q[i+j]-t*locator[j];\n    }\n   \
    \ for(std::size_t j=0;j<e;++j) if(!(q[j]==zero)) return std::nullopt;\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        F v{0};\n        for(auto j=k;j-- >0;) v=v*x[i]+out.coefficients[j];\n\
    \        if(!(v==y[i])) {\n            out.errors.push_back(i);\n            if(out.errors.size()>e)\
    \ return std::nullopt;\n        }\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  isVerificationFile: false
  path: daily/fps/ReedSolomonDecode.hpp
  requiredBy:
  - tests/daily_certificates_and_digits.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/ReedSolomonDecode.hpp
layout: document
title: "\u8AA4\u308A\u3092\u542B\u3080\u6A19\u672C\u70B9\u304B\u3089\u306E\u591A\u9805\
  \u5F0F\u5FA9\u5143"
---

## 問題

相異なる点での値の組が与えられる。最大 $$e$$ 件の誤りを許し、次数が $$k$$ 未満の多項式を復元する。

## API

`eez::daily::reed_solomon_decode<F>(x,y,k,e)`

`x,y` は長さ $$n$$ の `std::span<const F>`。相異なる評価点、$$k\ge1$$、$$n\ge k+2e$$ が必要で、次元違反・重複点は `std::invalid_argument`。密行列の大きさが型の上限を超えれば `std::length_error`。係数は厳密な体上で演算する。
復元できた場合は長さ $$k$$ の低次順係数 `coefficients`（末尾の0も含む）と、不一致の入力番号を0始まり昇順に並べた `errors`。実際の不一致数は $$e$$ 未満でもよい。指定半径で多項式がなければ `std::nullopt`。不正な入力とは区別する。
条件下の解は一意。高次・多数の標本には密な行列の負荷が大きい。生の整数に対する浮動小数点補間の代用ではない。

## 計算量

重複検査に $$O(n^2)$$ 回の等値比較。復元は $$O(n(k+2e)^2)$$ 回の体演算、領域 $$O(n(k+2e))$$。評価点の型に順序が不要な代わり、重複は全組比較する。

## 使用例

~~~cpp
#include "daily/fps/ReedSolomonDecode.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const std::vector<F> x{0,1,2,3}, y{1,3,99,7};
    const auto p=eez::daily::reed_solomon_decode<F>(x,y,2,1).value();
    assert(p.coefficients==std::vector<F>({1,2}) && p.errors==std::vector<std::size_t>({2}));
}
~~~
