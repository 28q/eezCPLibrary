---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_polynomial.cpp
    title: tests/daily_sparse_and_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/RationalReconstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/RationalReconstruction.hpp
  bundledCode: "#line 2 \"daily/math/RationalReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalReconstruction.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct ReconstructedFraction {\n    std::int64_t numerator;\n\
    \    std::uint64_t denominator;\n};\n\n// Unique reduced a/b with |a|<=A, 1<=b<=B\
    \ and a == residue*b (mod m).\n// Requires 2*A*B < m, and 1<=m<=INT64_MAX.\ninline\
    \ std::optional<ReconstructedFraction> reconstruct_rational(\n    std::uint64_t\
    \ residue, std::uint64_t m, std::uint64_t A, std::uint64_t B) {\n    using U =\
    \ std::uint64_t;\n    using I = std::int64_t;\n    if (!m || m > U(INT64_MAX)\
    \ || !B || A > (m-1)/2/B)\n        throw std::invalid_argument(\"rational reconstruction\
    \ requires 2*A*B < m\");\n    U old=m, r=residue%m;\n    I previous=0, t=1;\n\
    \    while (r>A) {\n        const U q=old/r;\n        const U remainder=old%r;\n\
    \        // Coefficients alternate signs and their magnitudes grow to at most\
    \ m.\n        const I next=previous-I(q)*t;\n        old=r; r=remainder;\n   \
    \     previous=t; t=next;\n    }\n    const U b=t<0 ? U(-t) : U(t);\n    if (!b\
    \ || b>B || std::gcd(r,b)!=1) return std::nullopt;\n    return ReconstructedFraction{t<0\
    \ ? -I(r) : I(r), b};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RationalReconstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/RationalReconstruction.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct ReconstructedFraction {\n    std::int64_t numerator;\n\
    \    std::uint64_t denominator;\n};\n\n// Unique reduced a/b with |a|<=A, 1<=b<=B\
    \ and a == residue*b (mod m).\n// Requires 2*A*B < m, and 1<=m<=INT64_MAX.\ninline\
    \ std::optional<ReconstructedFraction> reconstruct_rational(\n    std::uint64_t\
    \ residue, std::uint64_t m, std::uint64_t A, std::uint64_t B) {\n    using U =\
    \ std::uint64_t;\n    using I = std::int64_t;\n    if (!m || m > U(INT64_MAX)\
    \ || !B || A > (m-1)/2/B)\n        throw std::invalid_argument(\"rational reconstruction\
    \ requires 2*A*B < m\");\n    U old=m, r=residue%m;\n    I previous=0, t=1;\n\
    \    while (r>A) {\n        const U q=old/r;\n        const U remainder=old%r;\n\
    \        // Coefficients alternate signs and their magnitudes grow to at most\
    \ m.\n        const I next=previous-I(q)*t;\n        old=r; r=remainder;\n   \
    \     previous=t; t=next;\n    }\n    const U b=t<0 ? U(-t) : U(t);\n    if (!b\
    \ || b>B || std::gcd(r,b)!=1) return std::nullopt;\n    return ReconstructedFraction{t<0\
    \ ? -I(r) : I(r), b};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/RationalReconstruction.hpp
  requiredBy:
  - tests/daily_sparse_and_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/RationalReconstruction.hpp
layout: document
title: "\u5270\u4F59\u304B\u3089\u306E\u6709\u7406\u6570\u5FA9\u5143"
---

## 問題

剰余 $r$ と法 $m$、分子の絶対値上限 $A$、分母の上限 $B$ に対して、$a\equiv rb\pmod m$ を満たす既約分数 $a/b$ を求める。

## API

- `reconstruct_rational(r,m,A,B)`：$|a|\le A$、$1\le b\le B$、$\gcd(a,b)=1$ を満たす唯一の解を `ReconstructedFraction{numerator,denominator}` で返す。存在しなければ `std::nullopt`。
  分子は `int64_t`、分母は正の `uint64_t`。分子0の既約形は $0/1$。
- $1\le m\le2^{63}-1$、$B\ge1$、$2AB<m$ が必要。これらは一意性のための前提条件で、違反は `std::invalid_argument`。
- $r,m,A,B$ は `uint64_t`。$r$ は $m$ で自動的に剰余化する。負の剰余の代表値は非負に正規化してから渡す。

## 計算量

ユークリッド互除法で余りが $A$ 以下になる位置を探し、既約性と分母上限を調べる。$m\ge2$ なら $O(\log m)$ 回の整数演算（$m=1$ なら定数回）、領域 $O(1)$。

~~~cpp
#include "daily/math/RationalReconstruction.hpp"
#include <cassert>
int main() {
    const auto x = eez::daily::reconstruct_rational(34,101,2,3);
    assert(x && x->numerator == 1 && x->denominator == 3);
}
~~~
