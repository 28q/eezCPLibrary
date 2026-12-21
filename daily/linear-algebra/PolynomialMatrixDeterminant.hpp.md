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
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/PolynomialMatrixDeterminant.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PolynomialMatrixDeterminant.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/PolynomialMatrixDeterminant.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PolynomialMatrixDeterminant.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Entry polynomials\
    \ and the determinant have coefficients in ascending order.\ntemplate<class T,class\
    \ Inverse>\nstd::vector<T> polynomial_matrix_determinant(\n    const std::vector<std::vector<std::vector<T>>>&\
    \ a,const T& zero,\n    const T& one,Inverse inv) {\n    const auto n=a.size();\n\
    \    if(!n)return {one};\n    if(n>std::numeric_limits<std::size_t>::max()/n)\n\
    \        throw std::length_error(\"polynomial determinant matrix too large\");\n\
    \    std::vector<std::size_t> rows(n),cols(n);\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(a[i].size()!=n)throw std::invalid_argument(\"polynomial determinant\
    \ needs a square matrix\");\n        for(std::size_t j=0;j<n;++j){\n         \
    \   auto count=a[i][j].size();\n            while(count&&a[i][j][count-1]==zero)--count;\n\
    \            rows[i]=std::max(rows[i],count);\n            cols[j]=std::max(cols[j],count);\n\
    \        }\n    }\n    if(std::find(rows.begin(),rows.end(),0)!=rows.end()||\n\
    \       std::find(cols.begin(),cols.end(),0)!=cols.end())return {};\n    const\
    \ auto bound=[](const auto& lens){\n        std::size_t s=0;\n        for(auto\
    \ k:lens){\n            if(k-1>=std::numeric_limits<std::size_t>::max()-s)\n \
    \               throw std::length_error(\"polynomial determinant degree overflow\"\
    );\n            s+=k-1;\n        }\n        return s;\n    };\n    const auto\
    \ d=std::min(bound(rows),bound(cols));\n    std::vector<T> sample(d+1,zero),inv_integer(d+1,zero),\
    \ work(n*n,zero);\n    T point=zero;\n    for(std::size_t k=0;k<=d;++k,point=point+one){\n\
    \        if(k){\n            if(point==zero)throw std::invalid_argument(\"determinant\
    \ interpolation nodes repeat\");\n            inv_integer[k]=inv(point);\n   \
    \     }\n        for(std::size_t i=0;i<n;++i)\n            for(std::size_t j=0;j<n;++j){\n\
    \                T s=zero;\n                for(auto t=a[i][j].size();t-- >0;)s=s*point+a[i][j][t];\n\
    \                work[i*n+j]=s;\n            }\n        T determinant=one;\n \
    \       for(std::size_t j=0;j<n;++j){\n            auto i=j;\n            while(i<n&&work[i*n+j]==zero)++i;\n\
    \            if(i==n){determinant=zero;break;}\n            if(i!=j){\n      \
    \          for(auto c=j;c<n;++c)std::swap(work[j*n+c],work[i*n+c]);\n        \
    \        determinant=zero-determinant;\n            }\n            const auto\
    \ pivot=work[j*n+j];\n            determinant=determinant*pivot;\n           \
    \ if(j+1==n)break;\n            const T r=inv(pivot);\n            for(auto row=j+1;row<n;++row){\n\
    \                const T t=work[row*n+j]*r;\n                if(t==zero)continue;\n\
    \                for(auto c=j+1;c<n;++c)work[row*n+c]=work[row*n+c]-t*work[j*n+c];\n\
    \            }\n        }\n        sample[k]=determinant;\n    }\n    // Newton\
    \ forward basis: binom(x,k+1)=binom(x,k)*(x-k)/(k+1).\n    std::vector<T> out(d+1,zero),basis{one};\n\
    \    T k_ring=zero;\n    for(std::size_t k=0;k<=d;++k,k_ring=k_ring+one){\n  \
    \      for(std::size_t i=0;i<=k;++i)out[i]=out[i]+sample[0]*basis[i];\n      \
    \  if(k==d)break;\n        for(std::size_t i=0;i<d-k;++i)sample[i]=sample[i+1]-sample[i];\n\
    \        basis.push_back(zero);\n        for(std::size_t i=basis.size();i-- >0;)\n\
    \            basis[i]=((i?basis[i-1]:zero)-k_ring*basis[i])*inv_integer[k+1];\n\
    \    }\n    while(!out.empty()&&out.back()==zero)out.pop_back();\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PolynomialMatrixDeterminant.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PolynomialMatrixDeterminant.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Entry polynomials\
    \ and the determinant have coefficients in ascending order.\ntemplate<class T,class\
    \ Inverse>\nstd::vector<T> polynomial_matrix_determinant(\n    const std::vector<std::vector<std::vector<T>>>&\
    \ a,const T& zero,\n    const T& one,Inverse inv) {\n    const auto n=a.size();\n\
    \    if(!n)return {one};\n    if(n>std::numeric_limits<std::size_t>::max()/n)\n\
    \        throw std::length_error(\"polynomial determinant matrix too large\");\n\
    \    std::vector<std::size_t> rows(n),cols(n);\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(a[i].size()!=n)throw std::invalid_argument(\"polynomial determinant\
    \ needs a square matrix\");\n        for(std::size_t j=0;j<n;++j){\n         \
    \   auto count=a[i][j].size();\n            while(count&&a[i][j][count-1]==zero)--count;\n\
    \            rows[i]=std::max(rows[i],count);\n            cols[j]=std::max(cols[j],count);\n\
    \        }\n    }\n    if(std::find(rows.begin(),rows.end(),0)!=rows.end()||\n\
    \       std::find(cols.begin(),cols.end(),0)!=cols.end())return {};\n    const\
    \ auto bound=[](const auto& lens){\n        std::size_t s=0;\n        for(auto\
    \ k:lens){\n            if(k-1>=std::numeric_limits<std::size_t>::max()-s)\n \
    \               throw std::length_error(\"polynomial determinant degree overflow\"\
    );\n            s+=k-1;\n        }\n        return s;\n    };\n    const auto\
    \ d=std::min(bound(rows),bound(cols));\n    std::vector<T> sample(d+1,zero),inv_integer(d+1,zero),\
    \ work(n*n,zero);\n    T point=zero;\n    for(std::size_t k=0;k<=d;++k,point=point+one){\n\
    \        if(k){\n            if(point==zero)throw std::invalid_argument(\"determinant\
    \ interpolation nodes repeat\");\n            inv_integer[k]=inv(point);\n   \
    \     }\n        for(std::size_t i=0;i<n;++i)\n            for(std::size_t j=0;j<n;++j){\n\
    \                T s=zero;\n                for(auto t=a[i][j].size();t-- >0;)s=s*point+a[i][j][t];\n\
    \                work[i*n+j]=s;\n            }\n        T determinant=one;\n \
    \       for(std::size_t j=0;j<n;++j){\n            auto i=j;\n            while(i<n&&work[i*n+j]==zero)++i;\n\
    \            if(i==n){determinant=zero;break;}\n            if(i!=j){\n      \
    \          for(auto c=j;c<n;++c)std::swap(work[j*n+c],work[i*n+c]);\n        \
    \        determinant=zero-determinant;\n            }\n            const auto\
    \ pivot=work[j*n+j];\n            determinant=determinant*pivot;\n           \
    \ if(j+1==n)break;\n            const T r=inv(pivot);\n            for(auto row=j+1;row<n;++row){\n\
    \                const T t=work[row*n+j]*r;\n                if(t==zero)continue;\n\
    \                for(auto c=j+1;c<n;++c)work[row*n+c]=work[row*n+c]-t*work[j*n+c];\n\
    \            }\n        }\n        sample[k]=determinant;\n    }\n    // Newton\
    \ forward basis: binom(x,k+1)=binom(x,k)*(x-k)/(k+1).\n    std::vector<T> out(d+1,zero),basis{one};\n\
    \    T k_ring=zero;\n    for(std::size_t k=0;k<=d;++k,k_ring=k_ring+one){\n  \
    \      for(std::size_t i=0;i<=k;++i)out[i]=out[i]+sample[0]*basis[i];\n      \
    \  if(k==d)break;\n        for(std::size_t i=0;i<d-k;++i)sample[i]=sample[i+1]-sample[i];\n\
    \        basis.push_back(zero);\n        for(std::size_t i=basis.size();i-- >0;)\n\
    \            basis[i]=((i?basis[i-1]:zero)-k_ring*basis[i])*inv_integer[k+1];\n\
    \    }\n    while(!out.empty()&&out.back()==zero)out.pop_back();\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/PolynomialMatrixDeterminant.hpp
  requiredBy:
  - tests/daily_polynomial_and_count_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/PolynomialMatrixDeterminant.hpp
layout: document
title: "\u591A\u9805\u5F0F\u884C\u5217\u306E\u884C\u5217\u5F0F"
---

各要素が多項式である正方行列 $A(x)$ に対して、$\det A(x)$ の係数列を求める。

## API

- `polynomial_matrix_determinant(a,zero,one,inv)`：外側から行・列・係数を並べた `vector<vector<vector<T>>>` を受け取り、体上で計算する。各要素、戻り値とも低次係数から並べる。
  行列が正方形でなければ `std::invalid_argument`。
- 零多項式は空列、空行列の行列式は1。入力係数列の末尾の零は許し、戻り値の末尾の零は取り除く。零多項式だけの行・列があれば補間せず空列を返す。
- 行ごと・列ごとの最大次数の和の小さい方を $D$ として、標数は0または $D$ より大きいこと。補間点 $0,1,\ldots,D$ が必要なので、実際の行列式の次数が小さいだけでは十分ではない。
  `inv` は検査済みの非零元の逆元そのものを返す。補間点が0に戻って重複すれば `std::invalid_argument`。

## 計算量

行列の次数を $N$、入力係数の総数を $S$、評価点数を $P=D+1$ とする。時間 $O(P(N^3+S)+P^2)$、入力を除く領域 $O(N^2+P)$。各点で行列式を求め、Newton 補間で係数へ戻す。

~~~cpp
#include "daily/linear-algebra/PolynomialMatrixDeterminant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::vector<std::vector<F>>> a(2,std::vector<std::vector<F>>(2));
    a[0][0]={0,1};a[1][1]={1,1};
    a[0][1]={1};a[1][0]={2};
    const auto d=eez::daily::polynomial_matrix_determinant(a,F{0},F{1},[](F v){return v.inv();});
    assert(d.size()==3 && d[0]==F(-2) && d[1]==F(1) && d[2]==F(1));
}
~~~
