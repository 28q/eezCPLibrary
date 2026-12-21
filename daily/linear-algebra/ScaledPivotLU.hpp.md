---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_scaled_pivot_lu.cpp
    title: tests/daily_scaled_pivot_lu.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/ScaledPivotLU.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/ScaledPivotLU.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/ScaledPivotLU.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/ScaledPivotLU.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ScaledLUStatus { ready,small_pivot,nonfinite_factor };\n\nclass ScaledPivotLU\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    std::vector<V>\
    \ lu_;\n    V scales_;\n    std::vector<std::size_t> permutation_;\n    int permutation_sign_=1;\n\
    \    ScaledLUStatus status_=ScaledLUStatus::ready;\n\n    static bool finite(std::span<const\
    \ R> x) {\n        return std::all_of(x.begin(),x.end(),[](R v){return std::isfinite(v);});\n\
    \    }\n    void validate_rhs(std::span<const R> rhs) const {\n        if (rhs.size()!=size()||!finite(rhs))\
    \ throw std::invalid_argument(\"invalid scaled LU RHS\");\n    }\n\npublic:\n\
    \    struct LogDeterminant { int sign; R log_abs; };\n\n    // Factor P*D^(-1)*A\
    \ = L*U, where D contains original row max norms.\n    explicit ScaledPivotLU(std::vector<V>\
    \ matrix,R pivot_tolerance=64*std::numeric_limits<R>::epsilon()):\n        lu_(std::move(matrix)),scales_(size()),permutation_(size())\
    \ {\n        if (!(pivot_tolerance>=0&&pivot_tolerance<1)) throw std::invalid_argument(\"\
    invalid scaled LU tolerance\");\n        std::iota(permutation_.begin(),permutation_.end(),std::size_t{0});\n\
    \        for (std::size_t i=0;i<size();++i) {\n            auto& row=lu_[i];\n\
    \            if (row.size()!=size()||!finite(row)) throw std::invalid_argument(\"\
    invalid scaled LU matrix\");\n            for (const auto x:row) scales_[i]=std::max(scales_[i],std::abs(x));\n\
    \            if (scales_[i]==0) status_=ScaledLUStatus::small_pivot;\n       \
    \     else for (auto& x:row) x/=scales_[i];\n        }\n        if (!usable())\
    \ return;\n        for (std::size_t k=0;k<size();++k) {\n            std::size_t\
    \ p=k;\n            for (std::size_t i=k+1;i<size();++i)\n                if (std::abs(lu_[i][k])>std::abs(lu_[p][k]))\
    \ p=i;\n            if (std::abs(lu_[p][k])<=pivot_tolerance) {\n            \
    \    status_=ScaledLUStatus::small_pivot;\n                return;\n         \
    \   }\n            if (p!=k) {\n                lu_[p].swap(lu_[k]);\n       \
    \         std::swap(permutation_[p],permutation_[k]);\n                permutation_sign_=-permutation_sign_;\n\
    \            }\n            for (std::size_t i=k+1;i<size();++i) {\n         \
    \       const auto q=lu_[i][k]/lu_[k][k];\n                lu_[i][k]=q;\n    \
    \            for (std::size_t j=k+1;j<size();++j)\n                    lu_[i][j]=std::fma(-q,lu_[k][j],lu_[i][j]);\n\
    \                if (!finite(lu_[i])) { status_=ScaledLUStatus::nonfinite_factor;return;\
    \ }\n            }\n        }\n    }\n\n    std::size_t size() const noexcept\
    \ { return lu_.size(); }\n    ScaledLUStatus status() const noexcept { return\
    \ status_; }\n    bool usable() const noexcept { return status_==ScaledLUStatus::ready;\
    \ }\n\n    std::optional<LogDeterminant> determinant_log() const {\n        if\
    \ (!usable()) return std::nullopt;\n        int sign=permutation_sign_;\n    \
    \    R sum=0,carry=0;\n        for (std::size_t i=0;i<size();++i) {\n        \
    \    const auto p=lu_[i][i];\n            if (p<0) sign=-sign;\n            const\
    \ R add=std::log(scales_[permutation_[i]])+std::log(std::abs(p))-carry;\n    \
    \        const R next=sum+add;\n            carry=(next-sum)-add;\n          \
    \  sum=next;\n        }\n        return LogDeterminant{sign,sum};\n    }\n\n \
    \   std::optional<V> solve(std::span<const R> rhs) const {\n        validate_rhs(rhs);\n\
    \        if (!usable()) return std::nullopt;\n        V x(size());\n        for\
    \ (std::size_t i=0;i<size();++i) {\n            const auto original=permutation_[i];\n\
    \            R y=rhs[original]/scales_[original];\n            for (std::size_t\
    \ j=0;j<i;++j) y=std::fma(-lu_[i][j],x[j],y);\n            x[i]=y;\n        }\n\
    \        for (std::size_t i=size();i-->0;) {\n            for (std::size_t j=i+1;j<size();++j)\
    \ x[i]=std::fma(-lu_[i][j],x[j],x[i]);\n            x[i]/=lu_[i][i];\n       \
    \ }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU solve overflow\"\
    );\n        return x;\n    }\n\n    std::optional<V> solve_transposed(std::span<const\
    \ R> rhs) const {\n        validate_rhs(rhs);\n        if (!usable()) return std::nullopt;\n\
    \        V y(size()),x(size());\n        for (std::size_t i=0;i<size();++i) {\n\
    \            R z=rhs[i];\n            for (std::size_t j=0;j<i;++j) z=std::fma(-lu_[j][i],y[j],z);\n\
    \            y[i]=z/lu_[i][i];\n        }\n        for (std::size_t i=size();i-->0;)\
    \ {\n            for (std::size_t j=i+1;j<size();++j) y[i]=std::fma(-lu_[j][i],y[j],y[i]);\n\
    \            const auto original=permutation_[i];\n            x[original]=y[i]/scales_[original];\n\
    \        }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU transpose\
    \ solve overflow\");\n        return x;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/ScaledPivotLU.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/ScaledPivotLU.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ScaledLUStatus { ready,small_pivot,nonfinite_factor };\n\nclass ScaledPivotLU\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    std::vector<V>\
    \ lu_;\n    V scales_;\n    std::vector<std::size_t> permutation_;\n    int permutation_sign_=1;\n\
    \    ScaledLUStatus status_=ScaledLUStatus::ready;\n\n    static bool finite(std::span<const\
    \ R> x) {\n        return std::all_of(x.begin(),x.end(),[](R v){return std::isfinite(v);});\n\
    \    }\n    void validate_rhs(std::span<const R> rhs) const {\n        if (rhs.size()!=size()||!finite(rhs))\
    \ throw std::invalid_argument(\"invalid scaled LU RHS\");\n    }\n\npublic:\n\
    \    struct LogDeterminant { int sign; R log_abs; };\n\n    // Factor P*D^(-1)*A\
    \ = L*U, where D contains original row max norms.\n    explicit ScaledPivotLU(std::vector<V>\
    \ matrix,R pivot_tolerance=64*std::numeric_limits<R>::epsilon()):\n        lu_(std::move(matrix)),scales_(size()),permutation_(size())\
    \ {\n        if (!(pivot_tolerance>=0&&pivot_tolerance<1)) throw std::invalid_argument(\"\
    invalid scaled LU tolerance\");\n        std::iota(permutation_.begin(),permutation_.end(),std::size_t{0});\n\
    \        for (std::size_t i=0;i<size();++i) {\n            auto& row=lu_[i];\n\
    \            if (row.size()!=size()||!finite(row)) throw std::invalid_argument(\"\
    invalid scaled LU matrix\");\n            for (const auto x:row) scales_[i]=std::max(scales_[i],std::abs(x));\n\
    \            if (scales_[i]==0) status_=ScaledLUStatus::small_pivot;\n       \
    \     else for (auto& x:row) x/=scales_[i];\n        }\n        if (!usable())\
    \ return;\n        for (std::size_t k=0;k<size();++k) {\n            std::size_t\
    \ p=k;\n            for (std::size_t i=k+1;i<size();++i)\n                if (std::abs(lu_[i][k])>std::abs(lu_[p][k]))\
    \ p=i;\n            if (std::abs(lu_[p][k])<=pivot_tolerance) {\n            \
    \    status_=ScaledLUStatus::small_pivot;\n                return;\n         \
    \   }\n            if (p!=k) {\n                lu_[p].swap(lu_[k]);\n       \
    \         std::swap(permutation_[p],permutation_[k]);\n                permutation_sign_=-permutation_sign_;\n\
    \            }\n            for (std::size_t i=k+1;i<size();++i) {\n         \
    \       const auto q=lu_[i][k]/lu_[k][k];\n                lu_[i][k]=q;\n    \
    \            for (std::size_t j=k+1;j<size();++j)\n                    lu_[i][j]=std::fma(-q,lu_[k][j],lu_[i][j]);\n\
    \                if (!finite(lu_[i])) { status_=ScaledLUStatus::nonfinite_factor;return;\
    \ }\n            }\n        }\n    }\n\n    std::size_t size() const noexcept\
    \ { return lu_.size(); }\n    ScaledLUStatus status() const noexcept { return\
    \ status_; }\n    bool usable() const noexcept { return status_==ScaledLUStatus::ready;\
    \ }\n\n    std::optional<LogDeterminant> determinant_log() const {\n        if\
    \ (!usable()) return std::nullopt;\n        int sign=permutation_sign_;\n    \
    \    R sum=0,carry=0;\n        for (std::size_t i=0;i<size();++i) {\n        \
    \    const auto p=lu_[i][i];\n            if (p<0) sign=-sign;\n            const\
    \ R add=std::log(scales_[permutation_[i]])+std::log(std::abs(p))-carry;\n    \
    \        const R next=sum+add;\n            carry=(next-sum)-add;\n          \
    \  sum=next;\n        }\n        return LogDeterminant{sign,sum};\n    }\n\n \
    \   std::optional<V> solve(std::span<const R> rhs) const {\n        validate_rhs(rhs);\n\
    \        if (!usable()) return std::nullopt;\n        V x(size());\n        for\
    \ (std::size_t i=0;i<size();++i) {\n            const auto original=permutation_[i];\n\
    \            R y=rhs[original]/scales_[original];\n            for (std::size_t\
    \ j=0;j<i;++j) y=std::fma(-lu_[i][j],x[j],y);\n            x[i]=y;\n        }\n\
    \        for (std::size_t i=size();i-->0;) {\n            for (std::size_t j=i+1;j<size();++j)\
    \ x[i]=std::fma(-lu_[i][j],x[j],x[i]);\n            x[i]/=lu_[i][i];\n       \
    \ }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU solve overflow\"\
    );\n        return x;\n    }\n\n    std::optional<V> solve_transposed(std::span<const\
    \ R> rhs) const {\n        validate_rhs(rhs);\n        if (!usable()) return std::nullopt;\n\
    \        V y(size()),x(size());\n        for (std::size_t i=0;i<size();++i) {\n\
    \            R z=rhs[i];\n            for (std::size_t j=0;j<i;++j) z=std::fma(-lu_[j][i],y[j],z);\n\
    \            y[i]=z/lu_[i][i];\n        }\n        for (std::size_t i=size();i-->0;)\
    \ {\n            for (std::size_t j=i+1;j<size();++j) y[i]=std::fma(-lu_[j][i],y[j],y[i]);\n\
    \            const auto original=permutation_[i];\n            x[original]=y[i]/scales_[original];\n\
    \        }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU transpose\
    \ solve overflow\");\n        return x;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/ScaledPivotLU.hpp
  requiredBy:
  - tests/daily_scaled_pivot_lu.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/ScaledPivotLU.hpp
layout: document
title: "\u884C\u30B9\u30B1\u30FC\u30EB\u4ED8\u304D\u90E8\u5206\u30D4\u30DC\u30C3\u30C8\
  \ LU \u5206\u89E3"
---

## 問題

実正方行列 \\(A\\) と複数の右辺に対して、\\(Ax=b\\) や \\(A^\mathsf{T}x=b\\) を近似的に解く。
前計算を使い回し、行列式の符号と絶対値の対数も求める。

## API

- `ScaledPivotLU(A,pivot_tolerance)`: 有限成分の正方行列を long double で受け取る。
  既定の許容誤差は long double のイプシロンの 64 倍。
- `status()` / `usable()`: ready、small_pivot、nonfinite_factor。
  行を正規化した後の消去において、主成分が許容誤差以下なら small_pivot。
  これは真の行列式がゼロであることの証明ではない。
- `solve(b)` / `solve_transposed(b)`: 通常・転置の方程式を解く。
  利用できない分解では std::nullopt。求解の結果が非有限なら std::overflow_error。
- `determinant_log()`: 行列式の符号と \\(\log|\det A|\\)。
  利用できない分解では std::nullopt。空行列の行列式は 1。

形状・右辺長・有限性・許容誤差 \\(0\le t<1\\) に違反すると std::invalid_argument。
各行をその最大絶対成分で正規化してから最大絶対値のピボットを選ぶ。
行スケールの極端な差には対応しやすいが、悪条件を解消したり結果の誤差を保証したりするものではない。

## 計算量

次数 \\(N\\) として前計算 \\(O(N^3)\\)、求解一回 \\(O(N^2)\\)、対数行列式 \\(O(N)\\)、
保存領域 \\(O(N^2)\\)。
\\(P D^{-1} A=LU\\) を保存し、\\(D\\) を元の行スケール、\\(P\\) を行交換の置換として
右辺を変換した後、三角系を二つ解く。転置方程式でも同じ因子を使う。

## 使用例

~~~cpp
#include "daily/linear-algebra/ScaledPivotLU.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::ScaledPivotLU lu({ {2,1},{0,3} });
    const std::vector<long double> b{4,3};
    const auto solution=lu.solve(b);
    assert(solution&&std::abs((*solution)[0]-1.5L)<1e-12L&&std::abs((*solution)[1]-1)<1e-12L);
    assert(lu.determinant_log()->sign==1);
}
~~~
