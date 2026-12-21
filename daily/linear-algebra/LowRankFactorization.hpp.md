---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/LowRankFactorization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LowRankFactorization.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/LowRankFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LowRankFactorization.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct LowRankFactorization {\n\
    \    std::vector<std::size_t> columns; // Independent original column indices.\n\
    \    std::vector<std::vector<T>> left,right; // A=left*right.\n};\n\ntemplate<class\
    \ T,class Inverse>\nLowRankFactorization<T> low_rank_factorization(\n    const\
    \ std::vector<std::vector<T>>& a,std::size_t columns,\n    const T& zero,const\
    \ T& one,Inverse inv) {\n    const auto rows=a.size();\n    for(const auto& row:a)if(row.size()!=columns)throw\
    \ std::invalid_argument(\"low-rank matrix shape\");\n    LowRankFactorization<T>\
    \ out;\n    out.left.resize(rows);\n    std::vector<std::vector<T>> basis(rows),repr(rows);\n\
    \    std::vector<T> v(rows,zero);\n    for(std::size_t j=0;j<columns;++j){\n \
    \       for(std::size_t i=0;i<rows;++i)v[i]=a[i][j];\n        std::vector<T> coefficients(out.columns.size(),zero);\n\
    \        std::size_t k=0;\n        for(;k<rows;++k){\n            if(v[k]==zero)continue;\n\
    \            if(basis[k].empty())break;\n            const T scale=v[k];\n   \
    \         for(auto i=k;i<rows;++i)v[i]=v[i]-scale*basis[k][i];\n            for(std::size_t\
    \ i=0;i<repr[k].size();++i)\n                coefficients[i]=coefficients[i]+scale*repr[k][i];\n\
    \        }\n        if(k==rows){\n            for(std::size_t i=0;i<coefficients.size();++i)out.right[i][j]=coefficients[i];\n\
    \            continue;\n        }\n        const T z=inv(v[k]);\n        basis[k].assign(rows,zero);\n\
    \        for(auto i=k;i<rows;++i)basis[k][i]=z*v[i];\n        repr[k]=std::move(coefficients);\n\
    \        for(auto& x:repr[k])x=zero-z*x;\n        repr[k].push_back(z);\n    \
    \    out.columns.push_back(j);\n        out.right.emplace_back(columns,zero)[j]=one;\n\
    \        for(std::size_t i=0;i<rows;++i)out.left[i].push_back(a[i][j]);\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LowRankFactorization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/LowRankFactorization.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct LowRankFactorization {\n\
    \    std::vector<std::size_t> columns; // Independent original column indices.\n\
    \    std::vector<std::vector<T>> left,right; // A=left*right.\n};\n\ntemplate<class\
    \ T,class Inverse>\nLowRankFactorization<T> low_rank_factorization(\n    const\
    \ std::vector<std::vector<T>>& a,std::size_t columns,\n    const T& zero,const\
    \ T& one,Inverse inv) {\n    const auto rows=a.size();\n    for(const auto& row:a)if(row.size()!=columns)throw\
    \ std::invalid_argument(\"low-rank matrix shape\");\n    LowRankFactorization<T>\
    \ out;\n    out.left.resize(rows);\n    std::vector<std::vector<T>> basis(rows),repr(rows);\n\
    \    std::vector<T> v(rows,zero);\n    for(std::size_t j=0;j<columns;++j){\n \
    \       for(std::size_t i=0;i<rows;++i)v[i]=a[i][j];\n        std::vector<T> coefficients(out.columns.size(),zero);\n\
    \        std::size_t k=0;\n        for(;k<rows;++k){\n            if(v[k]==zero)continue;\n\
    \            if(basis[k].empty())break;\n            const T scale=v[k];\n   \
    \         for(auto i=k;i<rows;++i)v[i]=v[i]-scale*basis[k][i];\n            for(std::size_t\
    \ i=0;i<repr[k].size();++i)\n                coefficients[i]=coefficients[i]+scale*repr[k][i];\n\
    \        }\n        if(k==rows){\n            for(std::size_t i=0;i<coefficients.size();++i)out.right[i][j]=coefficients[i];\n\
    \            continue;\n        }\n        const T z=inv(v[k]);\n        basis[k].assign(rows,zero);\n\
    \        for(auto i=k;i<rows;++i)basis[k][i]=z*v[i];\n        repr[k]=std::move(coefficients);\n\
    \        for(auto& x:repr[k])x=zero-z*x;\n        repr[k].push_back(z);\n    \
    \    out.columns.push_back(j);\n        out.right.emplace_back(columns,zero)[j]=one;\n\
    \        for(std::size_t i=0;i<rows;++i)out.left[i].push_back(a[i][j]);\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/LowRankFactorization.hpp
  requiredBy:
  - tests/daily_polynomial_and_count_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/LowRankFactorization.hpp
layout: document
title: "\u4F4E\u30E9\u30F3\u30AF\u5206\u89E3\u3068\u72EC\u7ACB\u306A\u5217"
---

体上の行列 $A$ に対して、独立な列を選び、各列をその線形結合で表す分解 $A=UV$ を求める。

## API

- `low_rank_factorization(a,columns,zero,one,inv)`：選んだ元の列番号 `columns` と、2つの行列 `left`・`right` を返す。
- $U$ は元の列をそのまま並べた行列。$V$ の第 $j$ 列は $A$ の第 $j$ 列を表す係数。階数は選んだ列の数。
- 引数 `columns` は列数。$0$ 行の場合も指定する。体の完全な演算を使う。

## 計算量

$N$ 行 $M$ 列、階数 $r$ として、時間 $O(NM(r+1)+N+M)$、入力を除く領域は $O((N+M)(r+1))$。

~~~cpp
#include "daily/linear-algebra/LowRankFactorization.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::vector<F>> a(2);
    a[0]={1,2};a[1]={3,6};
    const auto f=eez::daily::low_rank_factorization(a,2,F{0},F{1},[](F v){return v.inv();});
    assert(f.columns.size()==1 && f.columns[0]==0 && f.right[0][1]==F(2));
}
~~~
