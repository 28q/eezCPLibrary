---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dense_matrix_exponential.cpp
    title: tests/daily_dense_matrix_exponential.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrixExponential.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrixExponential.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/DenseMatrixExponential.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrixExponential.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatrixExponentialStatus { success,scaling_limit,arithmetic_failure\
    \ };\n\nstruct DenseMatrixExponential {\n    std::vector<std::vector<long double>>\
    \ value;\n    std::size_t required_squarings=0;\n    MatrixExponentialStatus status=MatrixExponentialStatus::arithmetic_failure;\n\
    };\n\n// Scaling and squaring with the [8/8] Pad\xE9 approximant on ||scaled A||_inf\
    \ <= 1/2.\ninline DenseMatrixExponential dense_matrix_exponential(\n        std::vector<std::vector<long\
    \ double>> a,std::size_t max_squarings=64) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    using Mat=std::vector<V>;\n    const auto n=a.size();\n\
    \    R peak=0;\n    for (const auto& row:a) {\n        if (row.size()!=n) throw\
    \ std::invalid_argument(\"matrix exponential needs square matrix\");\n       \
    \ for (const auto x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite matrix exponential input\");\n            peak=std::max(peak,std::abs(x));\n\
    \        }\n    }\n    Mat even(n,V(n));\n    for (std::size_t i=0;i<n;++i) even[i][i]=1;\n\
    \    if (!peak) return {std::move(even),0,MatrixExponentialStatus::success};\n\
    \n    R relative_norm=0;\n    for (const auto& row:a) {\n        R sum=0;\n  \
    \      for (const auto x:row) sum+=std::abs(x)/peak;\n        relative_norm=std::max(relative_norm,sum);\n\
    \    }\n    int e1=0,e2=0;\n    const R peak_fraction=std::frexp(peak,&e1);\n\
    \    const R norm_fraction=std::frexp(relative_norm*peak_fraction,&e2);\n    const\
    \ int steps=std::max(0,e1+e2+(norm_fraction>0.5L?1:0));\n    DenseMatrixExponential\
    \ result;\n    result.required_squarings=static_cast<std::size_t>(steps);\n  \
    \  if (result.required_squarings>max_squarings) {\n        result.status=MatrixExponentialStatus::scaling_limit;\n\
    \        return result;\n    }\n    for (auto& row:a) for (auto& x:row) x=std::scalbn(x,-steps);\n\
    \n    const auto multiply=[&](const Mat& x,const Mat& y) {\n        Mat out(n,V(n));\n\
    \        for (std::size_t i=0;i<n;++i)\n            for (std::size_t k=0;k<n;++k)\n\
    \                for (std::size_t j=0;j<n;++j) out[i][j]+=x[i][k]*y[k][j];\n \
    \       return out;\n    };\n    const auto finite=[](const Mat& x) {\n      \
    \  for (const auto& row:x)\n            for (const auto v:row) if (!std::isfinite(v))\
    \ return false;\n        return true;\n    };\n    const auto add_scaled=[&](Mat&\
    \ dst,const Mat& src,R scalar) {\n        for (std::size_t i=0;i<n;++i)\n    \
    \        for (std::size_t j=0;j<n;++j) dst[i][j]+=src[i][j]*scalar;\n    };\n\
    \    constexpr unsigned degree=8;\n    std::array<R,degree+1> coeff{1};\n    for\
    \ (unsigned k=1;k<=degree;++k)\n        coeff[k]=coeff[k-1]*(degree-k+1)/(k*(2*degree-k+1));\n\
    \    Mat odd_factor(n,V(n));\n    for (std::size_t i=0;i<n;++i) odd_factor[i][i]=coeff[1];\n\
    \    const auto a2=multiply(a,a);\n    Mat power=a2;\n    for (unsigned k=2;k<=degree;k+=2)\
    \ {\n        add_scaled(even,power,coeff[k]);\n        if (k<degree) {\n     \
    \       add_scaled(odd_factor,power,coeff[k+1]);\n            power=multiply(power,a2);\n\
    \        }\n    }\n    const auto odd=multiply(a,odd_factor);\n    Mat rhs=even;\n\
    \    add_scaled(rhs,odd,1);\n    add_scaled(even,odd,-1);\n\n    // Solve (E-O)X=E+O\
    \ with one pivoted elimination shared by all RHS columns.\n    for (std::size_t\
    \ k=0;k<n;++k) {\n        auto pivot=k;\n        for (std::size_t i=k+1;i<n;++i)\n\
    \            if (std::abs(even[i][k])>std::abs(even[pivot][k])) pivot=i;\n   \
    \     if (even[pivot][k]==0||!std::isfinite(even[pivot][k])) return result;\n\
    \        if (pivot!=k) { even[pivot].swap(even[k]);rhs[pivot].swap(rhs[k]); }\n\
    \        for (std::size_t i=k+1;i<n;++i) {\n            const R factor=even[i][k]/even[k][k];\n\
    \            for (std::size_t j=k+1;j<n;++j) even[i][j]=std::fma(-factor,even[k][j],even[i][j]);\n\
    \            for (std::size_t j=0;j<n;++j) rhs[i][j]=std::fma(-factor,rhs[k][j],rhs[i][j]);\n\
    \        }\n    }\n    for (std::size_t i=n;i-->0;)\n        for (std::size_t\
    \ j=0;j<n;++j) {\n            R v=rhs[i][j];\n            for (std::size_t k=i+1;k<n;++k)\
    \ v=std::fma(-even[i][k],rhs[k][j],v);\n            rhs[i][j]=v/even[i][i];\n\
    \        }\n    if (!finite(rhs)) return result;\n    for (int k=0;k<steps;++k)\
    \ {\n        rhs=multiply(rhs,rhs);\n        if (!finite(rhs)) return result;\n\
    \    }\n    result.value=std::move(rhs);\n    result.status=MatrixExponentialStatus::success;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrixExponential.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrixExponential.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatrixExponentialStatus { success,scaling_limit,arithmetic_failure\
    \ };\n\nstruct DenseMatrixExponential {\n    std::vector<std::vector<long double>>\
    \ value;\n    std::size_t required_squarings=0;\n    MatrixExponentialStatus status=MatrixExponentialStatus::arithmetic_failure;\n\
    };\n\n// Scaling and squaring with the [8/8] Pad\xE9 approximant on ||scaled A||_inf\
    \ <= 1/2.\ninline DenseMatrixExponential dense_matrix_exponential(\n        std::vector<std::vector<long\
    \ double>> a,std::size_t max_squarings=64) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    using Mat=std::vector<V>;\n    const auto n=a.size();\n\
    \    R peak=0;\n    for (const auto& row:a) {\n        if (row.size()!=n) throw\
    \ std::invalid_argument(\"matrix exponential needs square matrix\");\n       \
    \ for (const auto x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite matrix exponential input\");\n            peak=std::max(peak,std::abs(x));\n\
    \        }\n    }\n    Mat even(n,V(n));\n    for (std::size_t i=0;i<n;++i) even[i][i]=1;\n\
    \    if (!peak) return {std::move(even),0,MatrixExponentialStatus::success};\n\
    \n    R relative_norm=0;\n    for (const auto& row:a) {\n        R sum=0;\n  \
    \      for (const auto x:row) sum+=std::abs(x)/peak;\n        relative_norm=std::max(relative_norm,sum);\n\
    \    }\n    int e1=0,e2=0;\n    const R peak_fraction=std::frexp(peak,&e1);\n\
    \    const R norm_fraction=std::frexp(relative_norm*peak_fraction,&e2);\n    const\
    \ int steps=std::max(0,e1+e2+(norm_fraction>0.5L?1:0));\n    DenseMatrixExponential\
    \ result;\n    result.required_squarings=static_cast<std::size_t>(steps);\n  \
    \  if (result.required_squarings>max_squarings) {\n        result.status=MatrixExponentialStatus::scaling_limit;\n\
    \        return result;\n    }\n    for (auto& row:a) for (auto& x:row) x=std::scalbn(x,-steps);\n\
    \n    const auto multiply=[&](const Mat& x,const Mat& y) {\n        Mat out(n,V(n));\n\
    \        for (std::size_t i=0;i<n;++i)\n            for (std::size_t k=0;k<n;++k)\n\
    \                for (std::size_t j=0;j<n;++j) out[i][j]+=x[i][k]*y[k][j];\n \
    \       return out;\n    };\n    const auto finite=[](const Mat& x) {\n      \
    \  for (const auto& row:x)\n            for (const auto v:row) if (!std::isfinite(v))\
    \ return false;\n        return true;\n    };\n    const auto add_scaled=[&](Mat&\
    \ dst,const Mat& src,R scalar) {\n        for (std::size_t i=0;i<n;++i)\n    \
    \        for (std::size_t j=0;j<n;++j) dst[i][j]+=src[i][j]*scalar;\n    };\n\
    \    constexpr unsigned degree=8;\n    std::array<R,degree+1> coeff{1};\n    for\
    \ (unsigned k=1;k<=degree;++k)\n        coeff[k]=coeff[k-1]*(degree-k+1)/(k*(2*degree-k+1));\n\
    \    Mat odd_factor(n,V(n));\n    for (std::size_t i=0;i<n;++i) odd_factor[i][i]=coeff[1];\n\
    \    const auto a2=multiply(a,a);\n    Mat power=a2;\n    for (unsigned k=2;k<=degree;k+=2)\
    \ {\n        add_scaled(even,power,coeff[k]);\n        if (k<degree) {\n     \
    \       add_scaled(odd_factor,power,coeff[k+1]);\n            power=multiply(power,a2);\n\
    \        }\n    }\n    const auto odd=multiply(a,odd_factor);\n    Mat rhs=even;\n\
    \    add_scaled(rhs,odd,1);\n    add_scaled(even,odd,-1);\n\n    // Solve (E-O)X=E+O\
    \ with one pivoted elimination shared by all RHS columns.\n    for (std::size_t\
    \ k=0;k<n;++k) {\n        auto pivot=k;\n        for (std::size_t i=k+1;i<n;++i)\n\
    \            if (std::abs(even[i][k])>std::abs(even[pivot][k])) pivot=i;\n   \
    \     if (even[pivot][k]==0||!std::isfinite(even[pivot][k])) return result;\n\
    \        if (pivot!=k) { even[pivot].swap(even[k]);rhs[pivot].swap(rhs[k]); }\n\
    \        for (std::size_t i=k+1;i<n;++i) {\n            const R factor=even[i][k]/even[k][k];\n\
    \            for (std::size_t j=k+1;j<n;++j) even[i][j]=std::fma(-factor,even[k][j],even[i][j]);\n\
    \            for (std::size_t j=0;j<n;++j) rhs[i][j]=std::fma(-factor,rhs[k][j],rhs[i][j]);\n\
    \        }\n    }\n    for (std::size_t i=n;i-->0;)\n        for (std::size_t\
    \ j=0;j<n;++j) {\n            R v=rhs[i][j];\n            for (std::size_t k=i+1;k<n;++k)\
    \ v=std::fma(-even[i][k],rhs[k][j],v);\n            rhs[i][j]=v/even[i][i];\n\
    \        }\n    if (!finite(rhs)) return result;\n    for (int k=0;k<steps;++k)\
    \ {\n        rhs=multiply(rhs,rhs);\n        if (!finite(rhs)) return result;\n\
    \    }\n    result.value=std::move(rhs);\n    result.status=MatrixExponentialStatus::success;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/DenseMatrixExponential.hpp
  requiredBy:
  - tests/daily_dense_matrix_exponential.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/DenseMatrixExponential.hpp
layout: document
title: "\u5BC6\u5B9F\u884C\u5217\u306E\u6307\u6570\u95A2\u6570"
---

## 問題

有限の実成分を持つ正方行列 \\(A\\) に対して、
\\(\exp(A)=\sum_{k\ge0} A^k/k!\\) の近似値を求める。
行列は対称でなくてよい。一定係数の線形常微分方程式や連続時間遷移に使える。

## API

`dense_matrix_exponential(A, max_squarings=64)`:
long double の行列を渡す。正方でない場合や非有限成分は std::invalid_argument。
空行列の結果は空行列、零行列の結果は単位行列。

- value: 行列指数関数の近似。計算を完了できなければ空。
- required_squarings: スケールを元に戻すために必要な二乗回数。
- status: success、scaling_limit、arithmetic_failure。
  scaling_limit は二乗回数の予算超過、arithmetic_failure は分母行列の消去失敗や非有限な計算結果。

success は有限の結果が得られたことを表す。悪条件や強い非正規性に対して精度の保証はない。
浮動小数点の桁落ち・アンダーフローは起こりうる。

## 計算量

$N$ 次行列に対し Padé 近似と各二乗はそれぞれ $O(N^3)$ 時間、作業領域は $O(N^2)$。二乗回数 $S$ は入力のノルムによる。
\\(B=2^{-S}A\\) の行和ノルムを約 \\(1/2\\) 以下に抑え、対角 \\([8/8]\\) Padé 近似を求める。
偶数次部 \\(E\\) と奇数次部 \\(O\\) に分けて \\((E-O)X=E+O\\) をピボット付き消去で解き、
\\(X\\) を \\(S\\) 回二乗して元のスケールに戻す。逆行列は明示的に構築しない。

## 使用例

~~~cpp
#include "daily/linear-algebra/DenseMatrixExponential.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=dense_matrix_exponential({ {0,1},{0,0} });
    assert(r.status==MatrixExponentialStatus::success);
    assert(std::abs(r.value[0][1]-1)<1e-12L);
}
~~~
