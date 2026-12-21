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
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/TridiagonalSystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/TridiagonalSystem.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/TridiagonalSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/TridiagonalSystem.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Exact field. Reuse a factorization\
    \ for multiple right-hand sides.\ntemplate<class T>\nclass TridiagonalSystem {\n\
    \    std::vector<T> lower_,diag_,upper_,second_,invdiag_;\n    std::vector<bool>\
    \ swapped_;\n    T determinant_;\n    bool singular_=false;\npublic:\n    template<class\
    \ Inverse>\n    TridiagonalSystem(std::vector<T> lower,std::vector<T> diag,std::vector<T>\
    \ upper,\n                      const T& zero,const T& one,Inverse inv)\n    \
    \    :lower_(std::move(lower)),diag_(std::move(diag)),upper_(std::move(upper)),\n\
    \         determinant_(one) {\n        const auto n=diag_.size(),adj=n?n-1:0;\n\
    \        if(lower_.size()!=adj||upper_.size()!=adj)\n            throw std::invalid_argument(\"\
    tridiagonal diagonal lengths do not match\");\n        second_.assign(n>=2?n-2:0,zero);\n\
    \        invdiag_.assign(n,zero);\n        swapped_.assign(adj,false);\n     \
    \   for(std::size_t i=0;i<n;++i){\n            if(diag_[i]==zero){\n         \
    \       if(i==adj||lower_[i]==zero){\n                    singular_=true;determinant_=zero;return;\n\
    \                }\n                // With a zero diagonal pivot, swapping adjacent\
    \ rows creates\n                // a second superdiagonal but no nonzero multiplier\
    \ at this step.\n                swapped_[i]=true;\n                diag_[i]=lower_[i];\n\
    \                std::swap(diag_[i+1],upper_[i]);\n                if(i+1<adj)\
    \ {\n                    second_[i]=upper_[i+1];\n                    upper_[i+1]=zero;\n\
    \                }\n                determinant_=zero-determinant_;\n        \
    \    }else if(i<adj){\n                invdiag_[i]=inv(diag_[i]);\n          \
    \      lower_[i]=lower_[i]*invdiag_[i];\n                diag_[i+1]=diag_[i+1]-lower_[i]*upper_[i];\n\
    \                determinant_=determinant_*diag_[i];\n                continue;\n\
    \            }\n            invdiag_[i]=inv(diag_[i]);\n            determinant_=determinant_*diag_[i];\n\
    \        }\n    }\n    std::size_t size() const{return diag_.size();}\n    bool\
    \ singular() const{return singular_;}\n    T determinant() const{return determinant_;}\n\
    \    std::optional<std::vector<T>> solve(std::vector<T> b) const {\n        const\
    \ auto n=size();\n        if(b.size()!=n)throw std::invalid_argument(\"tridiagonal\
    \ RHS length\");\n        if(singular_)return std::nullopt;\n        for(std::size_t\
    \ i=0;i+1<n;++i)\n            if(swapped_[i])std::swap(b[i],b[i+1]);\n       \
    \     else b[i+1]=b[i+1]-lower_[i]*b[i];\n        for(std::size_t i=n;i-- >0;){\n\
    \            if(i+1<n)b[i]=b[i]-upper_[i]*b[i+1];\n            if(i+2<n)b[i]=b[i]-second_[i]*b[i+2];\n\
    \            b[i]=b[i]*invdiag_[i];\n        }\n        return b;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/TridiagonalSystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/TridiagonalSystem.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Exact field. Reuse a factorization\
    \ for multiple right-hand sides.\ntemplate<class T>\nclass TridiagonalSystem {\n\
    \    std::vector<T> lower_,diag_,upper_,second_,invdiag_;\n    std::vector<bool>\
    \ swapped_;\n    T determinant_;\n    bool singular_=false;\npublic:\n    template<class\
    \ Inverse>\n    TridiagonalSystem(std::vector<T> lower,std::vector<T> diag,std::vector<T>\
    \ upper,\n                      const T& zero,const T& one,Inverse inv)\n    \
    \    :lower_(std::move(lower)),diag_(std::move(diag)),upper_(std::move(upper)),\n\
    \         determinant_(one) {\n        const auto n=diag_.size(),adj=n?n-1:0;\n\
    \        if(lower_.size()!=adj||upper_.size()!=adj)\n            throw std::invalid_argument(\"\
    tridiagonal diagonal lengths do not match\");\n        second_.assign(n>=2?n-2:0,zero);\n\
    \        invdiag_.assign(n,zero);\n        swapped_.assign(adj,false);\n     \
    \   for(std::size_t i=0;i<n;++i){\n            if(diag_[i]==zero){\n         \
    \       if(i==adj||lower_[i]==zero){\n                    singular_=true;determinant_=zero;return;\n\
    \                }\n                // With a zero diagonal pivot, swapping adjacent\
    \ rows creates\n                // a second superdiagonal but no nonzero multiplier\
    \ at this step.\n                swapped_[i]=true;\n                diag_[i]=lower_[i];\n\
    \                std::swap(diag_[i+1],upper_[i]);\n                if(i+1<adj)\
    \ {\n                    second_[i]=upper_[i+1];\n                    upper_[i+1]=zero;\n\
    \                }\n                determinant_=zero-determinant_;\n        \
    \    }else if(i<adj){\n                invdiag_[i]=inv(diag_[i]);\n          \
    \      lower_[i]=lower_[i]*invdiag_[i];\n                diag_[i+1]=diag_[i+1]-lower_[i]*upper_[i];\n\
    \                determinant_=determinant_*diag_[i];\n                continue;\n\
    \            }\n            invdiag_[i]=inv(diag_[i]);\n            determinant_=determinant_*diag_[i];\n\
    \        }\n    }\n    std::size_t size() const{return diag_.size();}\n    bool\
    \ singular() const{return singular_;}\n    T determinant() const{return determinant_;}\n\
    \    std::optional<std::vector<T>> solve(std::vector<T> b) const {\n        const\
    \ auto n=size();\n        if(b.size()!=n)throw std::invalid_argument(\"tridiagonal\
    \ RHS length\");\n        if(singular_)return std::nullopt;\n        for(std::size_t\
    \ i=0;i+1<n;++i)\n            if(swapped_[i])std::swap(b[i],b[i+1]);\n       \
    \     else b[i+1]=b[i+1]-lower_[i]*b[i];\n        for(std::size_t i=n;i-- >0;){\n\
    \            if(i+1<n)b[i]=b[i]-upper_[i]*b[i+1];\n            if(i+2<n)b[i]=b[i]-second_[i]*b[i+2];\n\
    \            b[i]=b[i]*invdiag_[i];\n        }\n        return b;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/TridiagonalSystem.hpp
  requiredBy:
  - tests/daily_exact_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/TridiagonalSystem.hpp
layout: document
title: "\u4E09\u91CD\u5BFE\u89D2\u884C\u5217\u306E\u7DDA\u5F62\u65B9\u7A0B\u5F0F"
---

三重対角行列 $A$ に対して、行列式と、指定した各右辺 $b$ に対する $Ax=b$ の一意解を求める。

## API

- `TridiagonalSystem<T>(lower,diag,upper,zero,one,inv)`：体上の三重対角行列を分解する。`diag[i]` は $A_{i,i}$、`lower[i]` は $A_{i+1,i}$、`upper[i]` は $A_{i,i+1}$ の順で、下・上対角は長さ $\max(N-1,0)$。`zero` と `one` は体の零元と乗法単位元、`inv` は非零のピボットの逆元を返す。
- `size()`、`singular()`、`determinant()`：サイズ・特異判定・行列式。空行列の行列式は1。
- `solve(b)`：同じ分解を再利用する。対角列や右辺の長さの不一致は `std::invalid_argument`。長さが正しく特異な場合は、解の存在にかかわらず `std::nullopt`。空行列なら空の解を返す。
- 零のピボットには必要な隣接行交換を行う。丸め誤差を考慮した数値解法ではない。

## 計算量

構築は $O(N)$ 回の体演算と高々 $N$ 回の逆元計算。各右辺は $O(N)$ 回の体演算で、逆元は再計算しない。格納領域は $O(N)$。

~~~cpp
#include "daily/linear-algebra/TridiagonalSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::TridiagonalSystem<F> f({2},{0,3},{1},0,1,[](F x){return x.inv();});
    assert(f.determinant()==F(-2));
    const auto x=f.solve({5,23});
    assert(x && (*x)[0]==F(4) && (*x)[1]==F(5));
}
~~~
