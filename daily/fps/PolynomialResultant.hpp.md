---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_polynomial.cpp
    title: tests/daily_sparse_and_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PolynomialResultant.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialResultant.hpp
  bundledCode: "#line 2 \"daily/fps/PolynomialResultant.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialResultant.hpp.html\n\
    #include <cstddef>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Sylvester resultant over an exact field, using classical Euclidean reductions.\n\
    // Zero input polynomial gives zero. Nonzero constants against constants give\
    \ one.\ntemplate<class T,class Inverse>\nT polynomial_resultant(std::vector<T>\
    \ a,std::vector<T> b,const T& zero,\n                        const T& one,Inverse\
    \ inverse) {\n    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero)\
    \ p.pop_back(); };\n    const auto power=[&](T x,std::size_t k){\n        T result=one;\n\
    \        while(k) {\n            if(k&1) result=result*x;\n            k>>=1;\n\
    \            if(k) x=x*x;\n        }\n        return result;\n    };\n    trim(a);\
    \ trim(b);\n    if(a.empty()||b.empty()) return zero;\n    T result=one;\n   \
    \ if(a.size()<b.size()){\n        if((a.size()%2==0)&&(b.size()%2==0)) result=zero-result;\n\
    \        a.swap(b);\n    }\n    while (b.size()>1) {\n        const auto m=a.size()-1,n=b.size()-1;\n\
    \        const T lead=b.back(), z=inverse(lead);\n        for(std::size_t k=m-n+1;k--\
    \ >0;){\n            const T c=a[k+n]*z;\n            for(std::size_t j=0;j<n;++j)\
    \ a[k+j]=a[k+j]-c*b[j];\n            a.pop_back();\n        }\n        trim(a);\n\
    \        if(a.empty()) return zero;\n        if((m&1)&&(n&1)) result=zero-result;\n\
    \        result=result*power(lead,m-(a.size()-1));\n        a.swap(b);\n    }\n\
    \    return result*power(b[0],a.size()-1);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialResultant.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialResultant.hpp.html\n\
    #include <cstddef>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Sylvester resultant over an exact field, using classical Euclidean reductions.\n\
    // Zero input polynomial gives zero. Nonzero constants against constants give\
    \ one.\ntemplate<class T,class Inverse>\nT polynomial_resultant(std::vector<T>\
    \ a,std::vector<T> b,const T& zero,\n                        const T& one,Inverse\
    \ inverse) {\n    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero)\
    \ p.pop_back(); };\n    const auto power=[&](T x,std::size_t k){\n        T result=one;\n\
    \        while(k) {\n            if(k&1) result=result*x;\n            k>>=1;\n\
    \            if(k) x=x*x;\n        }\n        return result;\n    };\n    trim(a);\
    \ trim(b);\n    if(a.empty()||b.empty()) return zero;\n    T result=one;\n   \
    \ if(a.size()<b.size()){\n        if((a.size()%2==0)&&(b.size()%2==0)) result=zero-result;\n\
    \        a.swap(b);\n    }\n    while (b.size()>1) {\n        const auto m=a.size()-1,n=b.size()-1;\n\
    \        const T lead=b.back(), z=inverse(lead);\n        for(std::size_t k=m-n+1;k--\
    \ >0;){\n            const T c=a[k+n]*z;\n            for(std::size_t j=0;j<n;++j)\
    \ a[k+j]=a[k+j]-c*b[j];\n            a.pop_back();\n        }\n        trim(a);\n\
    \        if(a.empty()) return zero;\n        if((m&1)&&(n&1)) result=zero-result;\n\
    \        result=result*power(lead,m-(a.size()-1));\n        a.swap(b);\n    }\n\
    \    return result*power(b[0],a.size()-1);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/PolynomialResultant.hpp
  requiredBy:
  - tests/daily_sparse_and_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialResultant.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u7D42\u7D50\u5F0F"
---

体上の2つの多項式 $A,B$ に対して、代数閉包での共通根の判定に使える Sylvester 終結式を求める。

## API

- `eez::daily::polynomial_resultant(a,b,zero,one,inverse)`：係数を低次順の `std::vector` で受け取り、終結式を係数型で返す。最高次数側の零は無視する。
- 両方が非零なら $\operatorname{Res}(A,B)=\operatorname{lc}(A)^{\deg B}\prod_{A(\alpha)=0}B(\alpha)$。根は代数閉包で重複度込み。非零多項式どうしでは、値が0であることと共通根があることは同値。
- `inverse(x)` は非零元の逆元。片方でも零多項式なら0、両方が非零定数なら1。$B$ が非零定数 $b$ で $A$ が非零なら $b^{\deg A}$。
- 長除法を使う小～中規模向け。

## 計算量

最高次数側の零も含む係数列長を $N,M$ とすると、標準ユークリッド互除法で $O((N+M)^2)$ 体演算、$O(N+M)$ 領域。両方の係数列が空なら定数。逆元は余り計算ごとに1回。

~~~cpp
#include "daily/fps/PolynomialResultant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F = eez::daily::ModInt<101>;
    auto r = eez::daily::polynomial_resultant(
        std::vector<F>{-2,1}, std::vector<F>{-5,1}, F{0},F{1},
        [](F x){return x.inv();});
    assert(r==F{-3});
}
~~~
