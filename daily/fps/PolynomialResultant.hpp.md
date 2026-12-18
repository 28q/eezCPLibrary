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
    links: []
  bundledCode: "#line 2 \"daily/fps/PolynomialResultant.hpp\"\n#include <cstddef>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Sylvester\
    \ resultant over an exact field, using classical Euclidean reductions.\n// Zero\
    \ input polynomial gives zero. Nonzero constants against constants give one.\n\
    template<class T,class Inverse>\nT polynomial_resultant(std::vector<T> a,std::vector<T>\
    \ b,const T& zero,\n                        const T& one,Inverse inverse) {\n\
    \    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero) p.pop_back();\
    \ };\n    const auto power=[&](T x,std::size_t k){\n        T result=one;\n  \
    \      while(k) {\n            if(k&1) result=result*x;\n            k>>=1;\n\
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
  code: "#pragma once\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Sylvester resultant over an exact field, using\
    \ classical Euclidean reductions.\n// Zero input polynomial gives zero. Nonzero\
    \ constants against constants give one.\ntemplate<class T,class Inverse>\nT polynomial_resultant(std::vector<T>\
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
  timestamp: '2026-12-19 01:55:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialResultant.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u7D42\u7D50\u5F0F"
---

体上の2つの多項式 $A,B$ に対して、共通根の有無に対応する Sylvester 終結式 $\operatorname{Res}(A,B)$ を求める。

## API

- `polynomial_resultant(a,b,zero,one,inverse)`：係数を低次順に受け取る。$A$ がモニックなら、重複を含む $A$ の全根での $B$ の値の積と同じ。
- `inverse(x)` は非ゼロ元の逆元。少なくとも一方がゼロ多項式なら0、両方が非ゼロ定数なら1とする。
- 長除法を使う小～中規模向け。

## 計算量

次数を $N,M$ として、標準ユークリッド互除法で $O((N+M+1)^2)$ 体演算、$O(N+M+1)$ 領域。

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
