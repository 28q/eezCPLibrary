---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cauchy_linear_system.cpp
    title: tests/daily_cauchy_linear_system.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/CauchyLinearSystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CauchyLinearSystem.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/CauchyLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CauchyLinearSystem.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Structured square system A[i,j]=1/(x[i]-y[j]),\
    \ over an exact field.\ntemplate<class Field>\nclass CauchyLinearSystem {\n  \
    \  std::vector<Field> x_,y_,left_,right_;\n    Field det_{1};\n\npublic:\n   \
    \ CauchyLinearSystem(std::vector<Field> x,std::vector<Field> y):x_(std::move(x)),y_(std::move(y))\
    \ {\n        const auto n=size();\n        if (y_.size()!=n) throw std::invalid_argument(\"\
    Cauchy node counts\");\n        const Field one{1},zero{};\n        left_.assign(n,one);\n\
    \        right_.assign(n,one);\n        std::vector<Field> dx(n,one),dy(n,one);\n\
    \        Field denominator{1};\n        for (std::size_t i=0;i<n;++i) {\n    \
    \        for (std::size_t j=i+1;j<n;++j) {\n                const Field a=x_[j]-x_[i],b=y_[j]-y_[i];\n\
    \                if (a==zero||b==zero) throw std::invalid_argument(\"repeated\
    \ Cauchy node\");\n                dx[i]=dx[i]*(zero-a);\n                dx[j]=dx[j]*a;\n\
    \                dy[i]=dy[i]*(zero-b);\n                dy[j]=dy[j]*b;\n     \
    \           det_=det_*a*(zero-b);\n            }\n            for (std::size_t\
    \ j=0;j<n;++j) {\n                const Field a=x_[i]-y_[j];\n               \
    \ if (a==zero) throw std::invalid_argument(\"overlapping Cauchy nodes\");\n  \
    \              left_[i]=left_[i]*a;\n                right_[j]=right_[j]*(zero-a);\n\
    \            }\n            denominator=denominator*left_[i];\n        }\n   \
    \     det_=det_/denominator;\n        for (std::size_t i=0;i<n;++i) {\n      \
    \      left_[i]=left_[i]/dx[i];\n            right_[i]=right_[i]/dy[i];\n    \
    \    }\n    }\n\n    std::size_t size() const noexcept { return x_.size(); }\n\
    \    const Field& determinant() const noexcept { return det_; }\n\n    // Row\
    \ j corresponds to y[j] and column i to x[i] in the inverse.\n    Field inverse_entry(std::size_t\
    \ j,std::size_t i) const {\n        if (i>=size()||j>=size()) throw std::out_of_range(\"\
    Cauchy inverse entry\");\n        return right_[j]*left_[i]/(y_[j]-x_[i]);\n \
    \   }\n\n    std::vector<Field> solve(std::span<const Field> rhs) const {\n  \
    \      const auto n=size();\n        if (rhs.size()!=n) throw std::invalid_argument(\"\
    Cauchy RHS size\");\n        std::vector<Field> weighted(n),out(n),delta(n),prefix(n+1,Field{1});\n\
    \        for (std::size_t i=0;i<n;++i) weighted[i]=left_[i]*rhs[i];\n        for\
    \ (std::size_t j=0;j<n;++j) {\n            for (std::size_t i=0;i<n;++i) {\n \
    \               delta[i]=y_[j]-x_[i];\n                prefix[i+1]=prefix[i]*delta[i];\n\
    \            }\n            Field inv=Field{1}/prefix[n],sum{};\n            for\
    \ (std::size_t i=n;i-->0;) {\n                sum=sum+weighted[i]*(prefix[i]*inv);\n\
    \                inv=inv*delta[i];\n            }\n            out[j]=right_[j]*sum;\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CauchyLinearSystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/CauchyLinearSystem.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Structured square system A[i,j]=1/(x[i]-y[j]),\
    \ over an exact field.\ntemplate<class Field>\nclass CauchyLinearSystem {\n  \
    \  std::vector<Field> x_,y_,left_,right_;\n    Field det_{1};\n\npublic:\n   \
    \ CauchyLinearSystem(std::vector<Field> x,std::vector<Field> y):x_(std::move(x)),y_(std::move(y))\
    \ {\n        const auto n=size();\n        if (y_.size()!=n) throw std::invalid_argument(\"\
    Cauchy node counts\");\n        const Field one{1},zero{};\n        left_.assign(n,one);\n\
    \        right_.assign(n,one);\n        std::vector<Field> dx(n,one),dy(n,one);\n\
    \        Field denominator{1};\n        for (std::size_t i=0;i<n;++i) {\n    \
    \        for (std::size_t j=i+1;j<n;++j) {\n                const Field a=x_[j]-x_[i],b=y_[j]-y_[i];\n\
    \                if (a==zero||b==zero) throw std::invalid_argument(\"repeated\
    \ Cauchy node\");\n                dx[i]=dx[i]*(zero-a);\n                dx[j]=dx[j]*a;\n\
    \                dy[i]=dy[i]*(zero-b);\n                dy[j]=dy[j]*b;\n     \
    \           det_=det_*a*(zero-b);\n            }\n            for (std::size_t\
    \ j=0;j<n;++j) {\n                const Field a=x_[i]-y_[j];\n               \
    \ if (a==zero) throw std::invalid_argument(\"overlapping Cauchy nodes\");\n  \
    \              left_[i]=left_[i]*a;\n                right_[j]=right_[j]*(zero-a);\n\
    \            }\n            denominator=denominator*left_[i];\n        }\n   \
    \     det_=det_/denominator;\n        for (std::size_t i=0;i<n;++i) {\n      \
    \      left_[i]=left_[i]/dx[i];\n            right_[i]=right_[i]/dy[i];\n    \
    \    }\n    }\n\n    std::size_t size() const noexcept { return x_.size(); }\n\
    \    const Field& determinant() const noexcept { return det_; }\n\n    // Row\
    \ j corresponds to y[j] and column i to x[i] in the inverse.\n    Field inverse_entry(std::size_t\
    \ j,std::size_t i) const {\n        if (i>=size()||j>=size()) throw std::out_of_range(\"\
    Cauchy inverse entry\");\n        return right_[j]*left_[i]/(y_[j]-x_[i]);\n \
    \   }\n\n    std::vector<Field> solve(std::span<const Field> rhs) const {\n  \
    \      const auto n=size();\n        if (rhs.size()!=n) throw std::invalid_argument(\"\
    Cauchy RHS size\");\n        std::vector<Field> weighted(n),out(n),delta(n),prefix(n+1,Field{1});\n\
    \        for (std::size_t i=0;i<n;++i) weighted[i]=left_[i]*rhs[i];\n        for\
    \ (std::size_t j=0;j<n;++j) {\n            for (std::size_t i=0;i<n;++i) {\n \
    \               delta[i]=y_[j]-x_[i];\n                prefix[i+1]=prefix[i]*delta[i];\n\
    \            }\n            Field inv=Field{1}/prefix[n],sum{};\n            for\
    \ (std::size_t i=n;i-->0;) {\n                sum=sum+weighted[i]*(prefix[i]*inv);\n\
    \                inv=inv*delta[i];\n            }\n            out[j]=right_[j]*sum;\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/CauchyLinearSystem.hpp
  requiredBy:
  - tests/daily_cauchy_linear_system.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/CauchyLinearSystem.hpp
layout: document
title: "Cauchy \u884C\u5217\u306E\u9023\u7ACB\u65B9\u7A0B\u5F0F"
---

## 問題

体の要素からなる長さ \\(N\\) の節点列 \\(x,y\\) と右辺 \\(b\\) に対して、
\\(A_{ij}=1/(x_i-y_j)\\) を係数とする連立方程式 \\(Az=b\\) を解く。
同じ節点列で複数の右辺を扱い、行列式や逆行列の成分も求める。
\\(x,y\\) の全 \\(2N\\) 要素は互いに異なること。

## API

- `CauchyLinearSystem<Field>(x,y)`: `vector<Field>` を2つ受け取り、節点を内部に所有する。要素数の不一致、節点の重複は std::invalid_argument。
- `size()` / `determinant()`: 行列の次数と行列式。空行列の行列式は 1。
- `solve(rhs)`: `span<const Field>` の右辺に対する一意な解を `vector<Field>` で返す。未知数の順は $y$ と同じ。右辺のサイズが不正なら std::invalid_argument。
- `inverse_entry(j,i)`: 逆行列の第 j 行・第 i 列。j は y の添字、i は x の添字。範囲外は std::out_of_range。

Field は厳密な体を使う。浮動小数点による悪条件の解消や、合成数を法とする一般の剰余環は対象外。

## 計算量

前計算・右辺ごとの求解ともに体演算 \\(O(N^2)\\)（除算は \\(O(N)\\) 回）。
行列式は計算済みの値を参照で返すため $O(1)$。逆行列の一成分は体演算 $O(1)$ で、除算を1回行う。保存・作業領域は $O(N)$。

\\(P_x(t)=\prod_i(t-x_i)\\)、\\(Q_y(t)=\prod_j(t-y_j)\\) とする。
\\(P(x_i)=b_iQ_y(x_i)\\) を補間する次数 \\(N-1\\) 以下の \\(P\\) を考えると、
部分分数の留数から \\(z_j=P(y_j)/Q'_y(y_j)\\)。
この補間式の節点重みだけを保存し、各行の分母の逆元を一回の除算でまとめて求める。

## 使用例

~~~cpp
#include "daily/linear-algebra/CauchyLinearSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<998244353>;
    const eez::daily::CauchyLinearSystem<F> plan({0},{2});
    const std::vector<F> b{3};
    assert(plan.solve(b)==std::vector<F>{-6});
}
~~~
