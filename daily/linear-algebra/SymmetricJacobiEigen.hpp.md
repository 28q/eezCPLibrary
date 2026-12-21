---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_symmetric_jacobi_eigen.cpp
    title: tests/daily_symmetric_jacobi_eigen.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricJacobiEigen.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricJacobiEigen.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SymmetricJacobiEigen.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricJacobiEigen.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class SymmetricEigenStatus { converged,sweep_limit,overflow };\nstruct\
    \ SymmetricJacobiEigen {\n    std::vector<long double> eigenvalues;\n    std::vector<std::vector<long\
    \ double>> eigenvectors; // eigenvectors[j][i]\n    long double max_scaled_off_diagonal=0;\n\
    \    std::size_t sweeps=0;\n    SymmetricEigenStatus status=SymmetricEigenStatus::sweep_limit;\n\
    };\n\n// Real symmetric dense eigendecomposition by orthogonal Jacobi rotations.\n\
    inline SymmetricJacobiEigen symmetric_jacobi_eigen(std::vector<std::vector<long\
    \ double>> a,\n        long double tolerance=1e-14L,std::size_t max_sweeps=80)\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    const auto n=a.size();\n\
    \    if (!(tolerance>0&&tolerance<1)) throw std::invalid_argument(\"invalid Jacobi\
    \ eigen tolerance\");\n    R scale=0;\n    for (const auto& row:a) {\n       \
    \ if (row.size()!=n) throw std::invalid_argument(\"Jacobi eigen needs square matrix\"\
    );\n        for (const R x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite Jacobi eigen input\");\n            scale=std::max(scale,std::abs(x));\n\
    \        }\n    }\n    for (std::size_t i=0;i<n;++i)\n        for (std::size_t\
    \ j=i+1;j<n;++j)\n            if (a[i][j]!=a[j][i]) throw std::invalid_argument(\"\
    Jacobi eigen requires symmetry\");\n    if (scale)\n        for (auto& row:a)\
    \ for (auto& x:row) x/=scale;\n    std::vector<V> v(n,V(n));\n    for (std::size_t\
    \ i=0;i<n;++i) v[i][i]=1;\n    SymmetricJacobiEigen out;\n    const auto off=[&]{\n\
    \        R peak=0;\n        for (std::size_t i=0;i<n;++i)\n            for (std::size_t\
    \ j=i+1;j<n;++j) peak=std::max(peak,std::abs(a[i][j]));\n        return peak;\n\
    \    };\n    out.max_scaled_off_diagonal=off();\n    while (out.sweeps<max_sweeps&&out.max_scaled_off_diagonal>tolerance)\
    \ {\n        for (std::size_t p=0;p<n;++p) for (std::size_t q=p+1;q<n;++q) {\n\
    \            const R cross=a[p][q];\n            if (std::abs(cross)<=tolerance)\
    \ continue;\n            const R delta=(a[q][q]-a[p][p])/2;\n            const\
    \ R t=cross/(delta+std::copysign(std::hypot(delta,cross),delta));\n          \
    \  const R c=1/std::sqrt(1+t*t),s=c*t;\n            a[p][p]-=t*cross;\n      \
    \      a[q][q]+=t*cross;\n            a[p][q]=a[q][p]=0;\n            for (std::size_t\
    \ k=0;k<n;++k) {\n                if (k!=p&&k!=q) {\n                    const\
    \ R x=a[k][p],y=a[k][q];\n                    a[k][p]=a[p][k]=c*x-s*y;\n     \
    \               a[k][q]=a[q][k]=s*x+c*y;\n                }\n                const\
    \ R x=v[p][k],y=v[q][k];\n                v[p][k]=c*x-s*y;\n                v[q][k]=s*x+c*y;\n\
    \            }\n        }\n        ++out.sweeps;\n        out.max_scaled_off_diagonal=off();\n\
    \    }\n    if (out.max_scaled_off_diagonal<=tolerance) out.status=SymmetricEigenStatus::converged;\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto x,auto y){return a[x][x]<a[y][y];});\n\
    \    out.eigenvalues.reserve(n);\n    out.eigenvectors.reserve(n);\n    for (const\
    \ auto j:order) {\n        const R eigenvalue=a[j][j]*scale;\n        if (!std::isfinite(eigenvalue))\
    \ {\n            out.status=SymmetricEigenStatus::overflow;\n            out.eigenvalues.clear();\n\
    \            out.eigenvectors.clear();\n            return out;\n        }\n \
    \       out.eigenvalues.push_back(eigenvalue);\n        out.eigenvectors.push_back(std::move(v[j]));\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricJacobiEigen.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricJacobiEigen.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class SymmetricEigenStatus { converged,sweep_limit,overflow };\nstruct\
    \ SymmetricJacobiEigen {\n    std::vector<long double> eigenvalues;\n    std::vector<std::vector<long\
    \ double>> eigenvectors; // eigenvectors[j][i]\n    long double max_scaled_off_diagonal=0;\n\
    \    std::size_t sweeps=0;\n    SymmetricEigenStatus status=SymmetricEigenStatus::sweep_limit;\n\
    };\n\n// Real symmetric dense eigendecomposition by orthogonal Jacobi rotations.\n\
    inline SymmetricJacobiEigen symmetric_jacobi_eigen(std::vector<std::vector<long\
    \ double>> a,\n        long double tolerance=1e-14L,std::size_t max_sweeps=80)\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    const auto n=a.size();\n\
    \    if (!(tolerance>0&&tolerance<1)) throw std::invalid_argument(\"invalid Jacobi\
    \ eigen tolerance\");\n    R scale=0;\n    for (const auto& row:a) {\n       \
    \ if (row.size()!=n) throw std::invalid_argument(\"Jacobi eigen needs square matrix\"\
    );\n        for (const R x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite Jacobi eigen input\");\n            scale=std::max(scale,std::abs(x));\n\
    \        }\n    }\n    for (std::size_t i=0;i<n;++i)\n        for (std::size_t\
    \ j=i+1;j<n;++j)\n            if (a[i][j]!=a[j][i]) throw std::invalid_argument(\"\
    Jacobi eigen requires symmetry\");\n    if (scale)\n        for (auto& row:a)\
    \ for (auto& x:row) x/=scale;\n    std::vector<V> v(n,V(n));\n    for (std::size_t\
    \ i=0;i<n;++i) v[i][i]=1;\n    SymmetricJacobiEigen out;\n    const auto off=[&]{\n\
    \        R peak=0;\n        for (std::size_t i=0;i<n;++i)\n            for (std::size_t\
    \ j=i+1;j<n;++j) peak=std::max(peak,std::abs(a[i][j]));\n        return peak;\n\
    \    };\n    out.max_scaled_off_diagonal=off();\n    while (out.sweeps<max_sweeps&&out.max_scaled_off_diagonal>tolerance)\
    \ {\n        for (std::size_t p=0;p<n;++p) for (std::size_t q=p+1;q<n;++q) {\n\
    \            const R cross=a[p][q];\n            if (std::abs(cross)<=tolerance)\
    \ continue;\n            const R delta=(a[q][q]-a[p][p])/2;\n            const\
    \ R t=cross/(delta+std::copysign(std::hypot(delta,cross),delta));\n          \
    \  const R c=1/std::sqrt(1+t*t),s=c*t;\n            a[p][p]-=t*cross;\n      \
    \      a[q][q]+=t*cross;\n            a[p][q]=a[q][p]=0;\n            for (std::size_t\
    \ k=0;k<n;++k) {\n                if (k!=p&&k!=q) {\n                    const\
    \ R x=a[k][p],y=a[k][q];\n                    a[k][p]=a[p][k]=c*x-s*y;\n     \
    \               a[k][q]=a[q][k]=s*x+c*y;\n                }\n                const\
    \ R x=v[p][k],y=v[q][k];\n                v[p][k]=c*x-s*y;\n                v[q][k]=s*x+c*y;\n\
    \            }\n        }\n        ++out.sweeps;\n        out.max_scaled_off_diagonal=off();\n\
    \    }\n    if (out.max_scaled_off_diagonal<=tolerance) out.status=SymmetricEigenStatus::converged;\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto x,auto y){return a[x][x]<a[y][y];});\n\
    \    out.eigenvalues.reserve(n);\n    out.eigenvectors.reserve(n);\n    for (const\
    \ auto j:order) {\n        const R eigenvalue=a[j][j]*scale;\n        if (!std::isfinite(eigenvalue))\
    \ {\n            out.status=SymmetricEigenStatus::overflow;\n            out.eigenvalues.clear();\n\
    \            out.eigenvectors.clear();\n            return out;\n        }\n \
    \       out.eigenvalues.push_back(eigenvalue);\n        out.eigenvectors.push_back(std::move(v[j]));\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SymmetricJacobiEigen.hpp
  requiredBy:
  - tests/daily_symmetric_jacobi_eigen.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SymmetricJacobiEigen.hpp
layout: document
title: "\u5BFE\u79F0\u5B9F\u884C\u5217\u306E Jacobi \u56FA\u6709\u5024\u5206\u89E3"
---

## 問題

密な対称実行列に対して、符号を保った固有値の列と、
対応する正規直交固有ベクトルを近似する。
特異値分解と異なり、負の固有値を絶対値に置き換えない。

## API

- `symmetric_jacobi_eigen(A,tolerance=1e-14L,max_sweeps=80)`:
  有限の long double を持つ正方・対称行列を渡す。対称性は値が厳密に一致することを要求する。
- eigenvalues は昇順、eigenvectors[j][i] は第 j 固有ベクトルの第 i 成分。
  同じ固有値や近い固有値の固有ベクトルの向き・基底は指定しない。
- status は converged、sweep_limit、overflow。
  converged は正規化して回転した行列の非対角成分の最大絶対値
  max_scaled_off_diagonal が許容誤差以下。sweeps は全組の走査回数。
  上限停止では打ち切り時の近似を返し、固有値が非有限となるときは結果ベクトルを空にする。

許容誤差は \\(0<\mathrm{tolerance}<1\\)。
初期行列は最大絶対成分で正規化する（零行列はそのまま）。
停止条件は変換後の非対角成分を測るもので、固有値の誤差区間を証明する機能ではない。

## 計算量

次数 \\(N\\)、走査回数 \\(I\\) に対して時間 \\(O(N^2+IN^3)\\)、補助空間 \\(O(N^2)\\)。
各走査で成分を一組ずつ選び、直交相似変換を掛けて非対角成分を消す。
固有ベクトルは使った回転を単位行列に適用して求める。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricJacobiEigen.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=symmetric_jacobi_eigen({ {1,2},{2,1} });
    assert(r.status==SymmetricEigenStatus::converged);
    assert(std::abs(r.eigenvalues[0]+1)<1e-12L&&std::abs(r.eigenvalues[1]-3)<1e-12L);
}
~~~
