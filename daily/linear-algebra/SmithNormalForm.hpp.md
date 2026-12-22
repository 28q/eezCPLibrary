---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_structure.cpp
    title: tests/daily_exact_structure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SmithNormalForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SmithNormalForm.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SmithNormalForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SmithNormalForm.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nstruct SmithNormalForm\
    \ {\n    std::vector<Int> diagonal;\n    std::optional<std::vector<std::vector<Int>>>\
    \ left,right;\n};\n\n// Integer Euclidean division and exact arithmetic. With\
    \ witnesses U*A*V=D.\ntemplate<class Int>\nSmithNormalForm<Int> smith_normal_form(std::vector<std::vector<Int>>\
    \ a,\n                                      std::size_t columns,bool witnesses=false)\
    \ {\n    const auto n=a.size(),m=columns;\n    for(const auto& row:a)if(row.size()!=m)throw\
    \ std::invalid_argument(\"Smith matrix shape\");\n    const Int zero=0,one=1;\n\
    \    SmithNormalForm<Int> result;\n    const auto identity=[&](std::size_t k){\n\
    \        std::vector<std::vector<Int>> z(k,std::vector<Int>(k,zero));\n      \
    \  for(std::size_t i=0;i<k;++i)z[i][i]=one;\n        return z;\n    };\n    if(witnesses){result.left=identity(n);result.right=identity(m);}\n\
    \    const auto swap_rows=[&](std::size_t i,std::size_t j){\n        a[i].swap(a[j]);\n\
    \        if(witnesses)(*result.left)[i].swap((*result.left)[j]);\n    };\n   \
    \ const auto swap_cols=[&](std::size_t i,std::size_t j){\n        for(auto& row:a)std::swap(row[i],row[j]);\n\
    \        if(witnesses)for(auto& row:*result.right)std::swap(row[i],row[j]);\n\
    \    };\n    const auto row_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(std::size_t l=0;l<m;++l)a[i][l]-=q*a[j][l];\n        if(witnesses)\n\
    \            for(std::size_t l=0;l<n;++l)(*result.left)[i][l]-=q*(*result.left)[j][l];\n\
    \    };\n    const auto col_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(auto& row:a)row[i]-=q*row[j];\n        if(witnesses)for(auto& row:*result.right)row[i]-=q*row[j];\n\
    \    };\n    for(std::size_t k=0;k<n&&k<m;++k){\n        std::size_t pi=n,pj=m;\n\
    \        for(std::size_t i=k;i<n&&pi==n;++i)\n            for(std::size_t j=k;j<m;++j)if(a[i][j]!=zero){pi=i;pj=j;break;}\n\
    \        if(pi==n)break;\n        swap_rows(k,pi);swap_cols(k,pj);\n        while(true){\n\
    \            bool retry=false;\n            for(std::size_t i=k+1;i<n;++i)if(a[i][k]!=zero){\n\
    \                const Int q=a[i][k]/a[k][k];\n                row_sub(i,k,q);\n\
    \                if(a[i][k]!=zero){swap_rows(i,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            for(std::size_t j=k+1;j<m;++j)if(a[k][j]!=zero){\n\
    \                const Int q=a[k][j]/a[k][k];\n                col_sub(j,k,q);\n\
    \                if(a[k][j]!=zero){swap_cols(j,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            // A nondivisible trailing\
    \ entry can be brought into the pivot row.\n            for(std::size_t i=k+1;i<n&&!retry;++i)\n\
    \                for(std::size_t j=k+1;j<m;++j)if(a[i][j]%a[k][k]!=zero){\n  \
    \                  const Int minus_one=zero-one;\n                    row_sub(k,i,minus_one);retry=true;break;\n\
    \                }\n            if(!retry)break;\n        }\n        if(a[k][k]<zero){\n\
    \            for(auto& x:a[k])x=-x;\n            if(witnesses)for(auto& x:(*result.left)[k])x=-x;\n\
    \        }\n        result.diagonal.push_back(a[k][k]);\n    }\n    result.diagonal.resize(n<m?n:m,zero);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SmithNormalForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SmithNormalForm.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nstruct SmithNormalForm\
    \ {\n    std::vector<Int> diagonal;\n    std::optional<std::vector<std::vector<Int>>>\
    \ left,right;\n};\n\n// Integer Euclidean division and exact arithmetic. With\
    \ witnesses U*A*V=D.\ntemplate<class Int>\nSmithNormalForm<Int> smith_normal_form(std::vector<std::vector<Int>>\
    \ a,\n                                      std::size_t columns,bool witnesses=false)\
    \ {\n    const auto n=a.size(),m=columns;\n    for(const auto& row:a)if(row.size()!=m)throw\
    \ std::invalid_argument(\"Smith matrix shape\");\n    const Int zero=0,one=1;\n\
    \    SmithNormalForm<Int> result;\n    const auto identity=[&](std::size_t k){\n\
    \        std::vector<std::vector<Int>> z(k,std::vector<Int>(k,zero));\n      \
    \  for(std::size_t i=0;i<k;++i)z[i][i]=one;\n        return z;\n    };\n    if(witnesses){result.left=identity(n);result.right=identity(m);}\n\
    \    const auto swap_rows=[&](std::size_t i,std::size_t j){\n        a[i].swap(a[j]);\n\
    \        if(witnesses)(*result.left)[i].swap((*result.left)[j]);\n    };\n   \
    \ const auto swap_cols=[&](std::size_t i,std::size_t j){\n        for(auto& row:a)std::swap(row[i],row[j]);\n\
    \        if(witnesses)for(auto& row:*result.right)std::swap(row[i],row[j]);\n\
    \    };\n    const auto row_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(std::size_t l=0;l<m;++l)a[i][l]-=q*a[j][l];\n        if(witnesses)\n\
    \            for(std::size_t l=0;l<n;++l)(*result.left)[i][l]-=q*(*result.left)[j][l];\n\
    \    };\n    const auto col_sub=[&](std::size_t i,std::size_t j,const Int& q){\n\
    \        for(auto& row:a)row[i]-=q*row[j];\n        if(witnesses)for(auto& row:*result.right)row[i]-=q*row[j];\n\
    \    };\n    for(std::size_t k=0;k<n&&k<m;++k){\n        std::size_t pi=n,pj=m;\n\
    \        for(std::size_t i=k;i<n&&pi==n;++i)\n            for(std::size_t j=k;j<m;++j)if(a[i][j]!=zero){pi=i;pj=j;break;}\n\
    \        if(pi==n)break;\n        swap_rows(k,pi);swap_cols(k,pj);\n        while(true){\n\
    \            bool retry=false;\n            for(std::size_t i=k+1;i<n;++i)if(a[i][k]!=zero){\n\
    \                const Int q=a[i][k]/a[k][k];\n                row_sub(i,k,q);\n\
    \                if(a[i][k]!=zero){swap_rows(i,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            for(std::size_t j=k+1;j<m;++j)if(a[k][j]!=zero){\n\
    \                const Int q=a[k][j]/a[k][k];\n                col_sub(j,k,q);\n\
    \                if(a[k][j]!=zero){swap_cols(j,k);retry=true;break;}\n       \
    \     }\n            if(retry)continue;\n            // A nondivisible trailing\
    \ entry can be brought into the pivot row.\n            for(std::size_t i=k+1;i<n&&!retry;++i)\n\
    \                for(std::size_t j=k+1;j<m;++j)if(a[i][j]%a[k][k]!=zero){\n  \
    \                  const Int minus_one=zero-one;\n                    row_sub(k,i,minus_one);retry=true;break;\n\
    \                }\n            if(!retry)break;\n        }\n        if(a[k][k]<zero){\n\
    \            for(auto& x:a[k])x=-x;\n            if(witnesses)for(auto& x:(*result.left)[k])x=-x;\n\
    \        }\n        result.diagonal.push_back(a[k][k]);\n    }\n    result.diagonal.resize(n<m?n:m,zero);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SmithNormalForm.hpp
  requiredBy:
  - tests/daily_exact_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SmithNormalForm.hpp
layout: document
title: "\u6574\u6570\u884C\u5217\u306ESmith\u6A19\u6E96\u5F62"
---

整数の長方形行列に対して、Smith標準形の対角成分と、必要ならその形に変換した行・列の行列を求める。

## API

- `eez::daily::smith_normal_form(a,columns,witnesses=false)`：$N\times M$ 行列を `std::vector<std::vector<Int>>` で渡す。`diagonal` の長さは $\min(N,M)$。非零成分は正で、それ以降の成分を割り切る。零は末尾に置く。
- `witnesses=true` の場合、$UAV=D$ を満たす整数のユニモジュラ行列 `left`（$N\times N$ の $U$）と `right`（$M\times M$ の $V$）を返す。$D$ は `diagonal` を対角に置いた $N\times M$ 行列。省略時は両方 `nullopt`。
- `columns` は空行列の場合も列数を定義する。各行が指定長と一致しなければ `invalid_argument`。行・列のどちらかが0なら `diagonal` は空。
- 整数型には負の値を含む正確な四則演算と剰余が必要。商・余りは $a=qb+r$ かつ $$\lvert r\rvert<\lvert b\rvert$$ を満たすものを使う。係数や変換行列の中間値のあふれは検査しない。固定幅で上限を保証できない場合は任意精度整数を使う。

## 計算量

各行・列変形は $O(N+M)$、ピボット探索や割り切りの確認は1回につき $O(NM)$ の整数演算。変形の回数と中間整数のビット長は入力に依存する。$N,M>0$ の保持領域は、変換行列なしで $O(NM)$、ありで $O(NM+N^2+M^2)$。列数0でも入力の行ベクタの管理領域 $O(N)$ がある。

~~~cpp
#include "daily/linear-algebra/SmithNormalForm.hpp"
#include <cassert>
int main() {
    std::vector<std::vector<long long>> a(2,std::vector<long long>(2));
    a[0][0]=6;a[1][1]=10;
    auto s=eez::daily::smith_normal_form(a,2,true);
    assert(s.diagonal[0]==2 && s.diagonal[1]==30 && s.left && s.right);
}
~~~
