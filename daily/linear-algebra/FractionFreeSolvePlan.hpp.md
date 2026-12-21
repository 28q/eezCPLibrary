---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fraction_free_smooth_chebyshev.cpp
    title: tests/daily_fraction_free_smooth_chebyshev.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/FractionFreeSolvePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/FractionFreeSolvePlan.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/FractionFreeSolvePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FractionFreeSolvePlan.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nclass FractionFreeSolvePlan\
    \ {\n    std::vector<std::vector<Int>> a_;\n    std::vector<std::size_t> swaps_;\n\
    \    Int det_=1;\n\npublic:\n    struct Solution { std::vector<Int> numerators;\
    \ Int denominator; };\n\n    // Exact integer / with no rounding at each elimination\
    \ and substitution division.\n    explicit FractionFreeSolvePlan(std::vector<std::vector<Int>>\
    \ a):a_(std::move(a)) {\n        const auto n=a_.size();\n        for (const auto&\
    \ row:a_)\n            if (row.size()!=n) throw std::invalid_argument(\"fraction-free\
    \ matrix shape\");\n        if (!n) return;\n        Int prev=1;\n        bool\
    \ negate=false;\n        swaps_.reserve(n-1);\n        for (std::size_t k=0;k+1<n;++k)\
    \ {\n            auto p=k;\n            while (p<n&&a_[p][k]==0) ++p;\n      \
    \      if (p==n) { det_=0; return; }\n            swaps_.push_back(p);\n     \
    \       if (p!=k) {\n                // Earlier entries store multipliers in the\
    \ original chronological row order.\n                for (std::size_t j=k;j<n;++j)\
    \ std::swap(a_[k][j],a_[p][j]);\n                negate=!negate;\n           \
    \ }\n            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\n\
    \                for (std::size_t j=k+1;j<n;++j)\n                    a_[i][j]=(a_[i][j]*pivot-a_[i][k]*a_[k][j])/prev;\n\
    \            prev=pivot;\n        }\n        det_=a_.back().back();\n        if\
    \ (negate) det_=-det_;\n    }\n\n    const Int& determinant() const noexcept {\
    \ return det_; }\n\n    std::optional<Solution> solve(std::vector<Int> b) const\
    \ {\n        const auto n=a_.size();\n        if (b.size()!=n) throw std::invalid_argument(\"\
    fraction-free RHS size\");\n        if (det_==0) return std::nullopt;\n      \
    \  Int denom=det_;\n        if (denom<0) denom=-denom;\n        Int prev=1;\n\
    \        for (std::size_t k=0;k+1<n;++k) {\n            std::swap(b[k],b[swaps_[k]]);\n\
    \            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\
    \ b[i]=(b[i]*pivot-a_[i][k]*b[k])/prev;\n            prev=pivot;\n        }\n\
    \        for (std::size_t i=n;i-->0;) {\n            Int z=b[i]*denom;\n     \
    \       for (std::size_t j=i+1;j<n;++j) z-=a_[i][j]*b[j];\n            b[i]=z/a_[i][i];\n\
    \        }\n        return Solution{std::move(b),std::move(denom)};\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/FractionFreeSolvePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/FractionFreeSolvePlan.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nclass FractionFreeSolvePlan\
    \ {\n    std::vector<std::vector<Int>> a_;\n    std::vector<std::size_t> swaps_;\n\
    \    Int det_=1;\n\npublic:\n    struct Solution { std::vector<Int> numerators;\
    \ Int denominator; };\n\n    // Exact integer / with no rounding at each elimination\
    \ and substitution division.\n    explicit FractionFreeSolvePlan(std::vector<std::vector<Int>>\
    \ a):a_(std::move(a)) {\n        const auto n=a_.size();\n        for (const auto&\
    \ row:a_)\n            if (row.size()!=n) throw std::invalid_argument(\"fraction-free\
    \ matrix shape\");\n        if (!n) return;\n        Int prev=1;\n        bool\
    \ negate=false;\n        swaps_.reserve(n-1);\n        for (std::size_t k=0;k+1<n;++k)\
    \ {\n            auto p=k;\n            while (p<n&&a_[p][k]==0) ++p;\n      \
    \      if (p==n) { det_=0; return; }\n            swaps_.push_back(p);\n     \
    \       if (p!=k) {\n                // Earlier entries store multipliers in the\
    \ original chronological row order.\n                for (std::size_t j=k;j<n;++j)\
    \ std::swap(a_[k][j],a_[p][j]);\n                negate=!negate;\n           \
    \ }\n            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\n\
    \                for (std::size_t j=k+1;j<n;++j)\n                    a_[i][j]=(a_[i][j]*pivot-a_[i][k]*a_[k][j])/prev;\n\
    \            prev=pivot;\n        }\n        det_=a_.back().back();\n        if\
    \ (negate) det_=-det_;\n    }\n\n    const Int& determinant() const noexcept {\
    \ return det_; }\n\n    std::optional<Solution> solve(std::vector<Int> b) const\
    \ {\n        const auto n=a_.size();\n        if (b.size()!=n) throw std::invalid_argument(\"\
    fraction-free RHS size\");\n        if (det_==0) return std::nullopt;\n      \
    \  Int denom=det_;\n        if (denom<0) denom=-denom;\n        Int prev=1;\n\
    \        for (std::size_t k=0;k+1<n;++k) {\n            std::swap(b[k],b[swaps_[k]]);\n\
    \            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\
    \ b[i]=(b[i]*pivot-a_[i][k]*b[k])/prev;\n            prev=pivot;\n        }\n\
    \        for (std::size_t i=n;i-->0;) {\n            Int z=b[i]*denom;\n     \
    \       for (std::size_t j=i+1;j<n;++j) z-=a_[i][j]*b[j];\n            b[i]=z/a_[i][i];\n\
    \        }\n        return Solution{std::move(b),std::move(denom)};\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/FractionFreeSolvePlan.hpp
  requiredBy:
  - tests/daily_fraction_free_smooth_chebyshev.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/FractionFreeSolvePlan.hpp
layout: document
title: "\u6574\u6570\u884C\u5217\u306E\u5206\u6570\u306A\u3057\u9023\u7ACB\u65B9\u7A0B\
  \u5F0F"
---

## 問題

正則な正方整数行列と複数の右辺に対して、各連立方程式の一意な有理解を分子列と正の共通分母で求める。行列の消去結果を右辺ごとに再利用する。

## API

- `FractionFreeSolvePlan<Int>(A)`: `std::vector<std::vector<Int>>` を値渡しで受け取る。正方でなければ `std::invalid_argument`。
- `determinant()`: 元の行列の符号付き行列式への定数参照。空行列の行列式は 1。
- `solve(b)`: 長さ $N$ の `std::vector<Int>` を値渡しで受け取り、`std::optional<Solution>` を返す。各座標の有理数表現は `numerators[i] / denominator`（整数除算はしない）。
  共通分母は $|\det A|$ で、約分しない。特異行列は右辺との整合性を判定せず `std::nullopt`。
  右辺サイズが不正なら、特異行列でも `std::invalid_argument`。空行列と空の右辺なら、分母1と空の分子列。

途中値まで正確な符号付き整数型を使う。固定幅型の範囲は検査しない。行列式が収まっても途中の積や符号反転が収まるとは限らない。
法付き整数や浮動小数点数を使う API ではない。

## 計算量

$N$ 次正方行列で前計算 $O(N^3)$、各右辺 $O(N^2)$、保存領域 $O(N^2)$。
整数のビット長は含まない。Bareiss の小行列式の恒等式により、
拡大行列でも直前の主成分での除算は割り切れる。
最後の後退代入は $|\det A|$ 倍された有理解を求めるため、Cramer の公式から全座標が整数になる。

## 使用例

~~~cpp
#include "daily/linear-algebra/FractionFreeSolvePlan.hpp"
#include <cassert>
int main() {
    const eez::daily::FractionFreeSolvePlan<long long> plan({ {2,0},{0,3} });
    auto s=plan.solve({1,1});
    assert(s&&s->denominator==6&&s->numerators[0]==3&&s->numerators[1]==2);
}
~~~
