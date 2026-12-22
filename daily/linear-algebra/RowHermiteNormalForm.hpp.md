---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadrature_hermite_obstacles.cpp
    title: tests/daily_quadrature_hermite_obstacles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/RowHermiteNormalForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RowHermiteNormalForm.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/RowHermiteNormalForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RowHermiteNormalForm.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class Int>\nstruct RowHermiteNormalForm {\n\
    \    std::vector<std::vector<Int>> form;\n    std::vector<std::size_t> pivot_columns;\n\
    \    std::optional<std::vector<std::vector<Int>>> left;\n};\n\n// Nonzero rows\
    \ are at the top, with positive pivots and reduced entries above them.\ntemplate<class\
    \ Int>\nRowHermiteNormalForm<Int> row_hermite_normal_form(\n        std::vector<std::vector<Int>>\
    \ a, std::size_t cols, bool witness=false) {\n    const auto n=a.size();\n   \
    \ for (const auto& row:a)\n        if (row.size()!=cols) throw std::invalid_argument(\"\
    Hermite matrix shape\");\n    RowHermiteNormalForm<Int> out;\n    out.form.swap(a);\n\
    \    auto& h=out.form;\n    if (witness) {\n        out.left.emplace(n,std::vector<Int>(n));\n\
    \        for (std::size_t i=0;i<n;++i) (*out.left)[i][i]=1;\n    }\n    const\
    \ auto swap_rows=[&](std::size_t i,std::size_t j) {\n        h[i].swap(h[j]);\n\
    \        if (witness) (*out.left)[i].swap((*out.left)[j]);\n    };\n    const\
    \ auto subtract=[&](std::size_t i,std::size_t j,std::size_t begin,const Int& q)\
    \ {\n        for (std::size_t c=begin;c<cols;++c) h[i][c]-=q*h[j][c];\n      \
    \  if (witness)\n            for (std::size_t c=0;c<n;++c) (*out.left)[i][c]-=q*(*out.left)[j][c];\n\
    \    };\n    std::size_t rank=0;\n    for (std::size_t c=0;c<cols&&rank<n;++c)\
    \ {\n        std::size_t p=rank;\n        while (p<n&&h[p][c]==0) ++p;\n     \
    \   if (p==n) continue;\n        swap_rows(p,rank);\n        for (std::size_t\
    \ i=rank+1;i<n;++i) {\n            while (h[i][c]!=0) {\n                const\
    \ Int q=h[rank][c]/h[i][c];\n                subtract(rank,i,c,q);\n         \
    \       swap_rows(rank,i);\n            }\n        }\n        if (h[rank][c]<0)\
    \ {\n            for (std::size_t j=c;j<cols;++j) h[rank][j]=-h[rank][j];\n  \
    \          if (witness) for (auto& z:(*out.left)[rank]) z=-z;\n        }\n   \
    \     for (std::size_t i=0;i<rank;++i) {\n            Int q=h[i][c]/h[rank][c];\n\
    \            if (h[i][c]%h[rank][c]<0) --q;\n            if (q!=0) subtract(i,rank,c,q);\n\
    \        }\n        out.pivot_columns.push_back(c);\n        ++rank;\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RowHermiteNormalForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/RowHermiteNormalForm.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class Int>\nstruct RowHermiteNormalForm {\n\
    \    std::vector<std::vector<Int>> form;\n    std::vector<std::size_t> pivot_columns;\n\
    \    std::optional<std::vector<std::vector<Int>>> left;\n};\n\n// Nonzero rows\
    \ are at the top, with positive pivots and reduced entries above them.\ntemplate<class\
    \ Int>\nRowHermiteNormalForm<Int> row_hermite_normal_form(\n        std::vector<std::vector<Int>>\
    \ a, std::size_t cols, bool witness=false) {\n    const auto n=a.size();\n   \
    \ for (const auto& row:a)\n        if (row.size()!=cols) throw std::invalid_argument(\"\
    Hermite matrix shape\");\n    RowHermiteNormalForm<Int> out;\n    out.form.swap(a);\n\
    \    auto& h=out.form;\n    if (witness) {\n        out.left.emplace(n,std::vector<Int>(n));\n\
    \        for (std::size_t i=0;i<n;++i) (*out.left)[i][i]=1;\n    }\n    const\
    \ auto swap_rows=[&](std::size_t i,std::size_t j) {\n        h[i].swap(h[j]);\n\
    \        if (witness) (*out.left)[i].swap((*out.left)[j]);\n    };\n    const\
    \ auto subtract=[&](std::size_t i,std::size_t j,std::size_t begin,const Int& q)\
    \ {\n        for (std::size_t c=begin;c<cols;++c) h[i][c]-=q*h[j][c];\n      \
    \  if (witness)\n            for (std::size_t c=0;c<n;++c) (*out.left)[i][c]-=q*(*out.left)[j][c];\n\
    \    };\n    std::size_t rank=0;\n    for (std::size_t c=0;c<cols&&rank<n;++c)\
    \ {\n        std::size_t p=rank;\n        while (p<n&&h[p][c]==0) ++p;\n     \
    \   if (p==n) continue;\n        swap_rows(p,rank);\n        for (std::size_t\
    \ i=rank+1;i<n;++i) {\n            while (h[i][c]!=0) {\n                const\
    \ Int q=h[rank][c]/h[i][c];\n                subtract(rank,i,c,q);\n         \
    \       swap_rows(rank,i);\n            }\n        }\n        if (h[rank][c]<0)\
    \ {\n            for (std::size_t j=c;j<cols;++j) h[rank][j]=-h[rank][j];\n  \
    \          if (witness) for (auto& z:(*out.left)[rank]) z=-z;\n        }\n   \
    \     for (std::size_t i=0;i<rank;++i) {\n            Int q=h[i][c]/h[rank][c];\n\
    \            if (h[i][c]%h[rank][c]<0) --q;\n            if (q!=0) subtract(i,rank,c,q);\n\
    \        }\n        out.pivot_columns.push_back(c);\n        ++rank;\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/RowHermiteNormalForm.hpp
  requiredBy:
  - tests/daily_quadrature_hermite_obstacles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/RowHermiteNormalForm.hpp
layout: document
title: "\u884C\u30A8\u30EB\u30DF\u30FC\u30C8\u6A19\u6E96\u5F62"
---

## 問題

整数行列に対して、行が張る整数格子を保つ行エルミート標準形と、必要なら変換行列を求める。

## API

`eez::daily::row_hermite_normal_form(A,cols,witness=false)`：入力行列は `std::vector<std::vector<Int>>` で値渡し。
`form` は元と同じ形の $H$、`pivot_columns` は非零行ごとの主成分の0始まり列番号。
`witness=true` の場合だけ、`left` に $UA=H$ を満たす $n\times n$ の整数行列 $U$（行列式 $\pm1$）を返す。省略時は `std::nullopt`。
空行列でも列数を指定できる。各行の幅が `cols` と違えば `std::invalid_argument`。列0・行数正、または零行列で変換を要求した場合、変換は単位行列。

非ゼロ行は先頭に集まる。主成分は正で、列番号は狭義単調増加。
主成分と同じ列で、その上にある値は主成分未満の非負整数にそろう。
Smith 標準形と異なり列操作を行わない。
符号付き整数型の除算はゼロ方向への切り捨てを前提とする。
固定幅型の途中値は検査しない。必要なら任意精度整数型を使う。

## 計算量

行数・列数・階数を $n,m,r$、変換行列の有無を $$w\in\{0,1\}$$、
一組の行の Euclid 反復の最大回数を $E$ とする。
時間は行幅検査・初期化と整数演算を含めて $O(n+nm+wn^2+r(n-1)(m+wn)(1+E))$。
変換を要求すれば階数0でも $O(n^2)$ の変換行列を構築する。結果の $H$ を除いた追加領域は $O(r+wn^2)$。
演算数に整数のビット長の増加は含まない。
整数行操作で格子を保ちながら列ごとに消去する。使う主成分行は以前の列がゼロなので、それらは更新されない。

## 使用例

~~~cpp
#include "daily/linear-algebra/RowHermiteNormalForm.hpp"
#include <cassert>
int main() {
    const auto h=eez::daily::row_hermite_normal_form<long long>({ {4,6},{2,6} },2,true);
    assert(h.form[0][0]==2&&h.form[0][1]==0&&h.form[1][1]==6&&h.left);
}
~~~
