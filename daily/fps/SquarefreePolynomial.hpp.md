---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_series_and_factorization.cpp
    title: tests/daily_series_and_factorization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/SquarefreePolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SquarefreePolynomial.hpp
  bundledCode: "#line 2 \"daily/fps/SquarefreePolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SquarefreePolynomial.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct SquarefreePolynomial {\n\
    \    T leading;\n    // Each nonconstant monic factor is squarefree and paired\
    \ with its multiplicity.\n    std::vector<std::pair<std::vector<T>,std::size_t>>\
    \ factors;\n};\n\ntemplate<class T,class Inverse,class FrobeniusRoot>\nSquarefreePolynomial<T>\
    \ squarefree_polynomial(std::vector<T> f,std::size_t p,\n    const T& zero,const\
    \ T& one,Inverse inv,FrobeniusRoot frobenius_root) {\n    if(p<2) throw std::invalid_argument(\"\
    prime characteristic required\");\n    const auto trim=[&](auto& a){while(!a.empty()&&a.back()==zero)a.pop_back();};\n\
    \    trim(f);\n    if(f.empty()) throw std::invalid_argument(\"squarefree decomposition\
    \ of zero polynomial\");\n    SquarefreePolynomial<T> result{f.back(),{}};\n \
    \   const T unit=inv(f.back());\n    for(auto& x:f)x=x*unit;\n\n    const auto\
    \ div=[&](std::vector<T> a,const std::vector<T>& b){\n        std::vector<T> q(a.size()>=b.size()\
    \ ? a.size()-b.size()+1 : 0,zero);\n        const T z=(b.back()==one ? one : inv(b.back()));\n\
    \        for(std::size_t i=q.size();i-- >0;){\n            q[i]=a.back()*z;\n\
    \            for(std::size_t j=0;j+1<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];\n \
    \           a.pop_back();\n        }\n        trim(a);\n        return std::pair{std::move(q),std::move(a)};\n\
    \    };\n    const auto gcd=[&](std::vector<T> a,std::vector<T> b){\n        while(!b.empty()){\n\
    \            auto r=div(std::move(a),b).second;\n            a=std::move(b);b=std::move(r);\n\
    \        }\n        const T z=inv(a.back());\n        for(auto& x:a)x=x*z;\n \
    \       return a;\n    };\n    const auto exact=[&](std::vector<T> a,const std::vector<T>&\
    \ b){\n        auto [q,r]=div(std::move(a),b);\n        if(!r.empty())throw std::invalid_argument(\"\
    inexact division in squarefree decomposition\");\n        return q;\n    };\n\
    \    std::size_t multiplier=1;\n    while(f.size()>1){\n        std::vector<T>\
    \ derivative(f.size()-1,zero);\n        T i_ring=one;\n        for(std::size_t\
    \ i=1;i<f.size();++i){\n            derivative[i-1]=f[i]*i_ring;i_ring=i_ring+one;\n\
    \        }\n        trim(derivative);\n        auto common=gcd(f,std::move(derivative));\n\
    \        auto w=exact(std::move(f),common);\n        for(std::size_t i=1;w.size()>1;++i){\n\
    \            auto y=gcd(w,common);\n            auto z=exact(std::move(w),y);\n\
    \            if(z.size()>1)result.factors.emplace_back(std::move(z),i*multiplier);\n\
    \            common=exact(std::move(common),y);\n            w=std::move(y);\n\
    \        }\n        if(common.size()<=1)break;\n        std::vector<T> next((common.size()-1)/p+1,zero);\n\
    \        for(std::size_t i=0;i<common.size();++i){\n            if(i%p==0)next[i/p]=frobenius_root(common[i]);\n\
    \            else if(!(common[i]==zero))throw std::invalid_argument(\"wrong field\
    \ characteristic\");\n        }\n        trim(next);\n        if(next.empty())throw\
    \ std::invalid_argument(\"invalid Frobenius root\");\n        multiplier*=p;\n\
    \        f=std::move(next);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SquarefreePolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/SquarefreePolynomial.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct SquarefreePolynomial {\n\
    \    T leading;\n    // Each nonconstant monic factor is squarefree and paired\
    \ with its multiplicity.\n    std::vector<std::pair<std::vector<T>,std::size_t>>\
    \ factors;\n};\n\ntemplate<class T,class Inverse,class FrobeniusRoot>\nSquarefreePolynomial<T>\
    \ squarefree_polynomial(std::vector<T> f,std::size_t p,\n    const T& zero,const\
    \ T& one,Inverse inv,FrobeniusRoot frobenius_root) {\n    if(p<2) throw std::invalid_argument(\"\
    prime characteristic required\");\n    const auto trim=[&](auto& a){while(!a.empty()&&a.back()==zero)a.pop_back();};\n\
    \    trim(f);\n    if(f.empty()) throw std::invalid_argument(\"squarefree decomposition\
    \ of zero polynomial\");\n    SquarefreePolynomial<T> result{f.back(),{}};\n \
    \   const T unit=inv(f.back());\n    for(auto& x:f)x=x*unit;\n\n    const auto\
    \ div=[&](std::vector<T> a,const std::vector<T>& b){\n        std::vector<T> q(a.size()>=b.size()\
    \ ? a.size()-b.size()+1 : 0,zero);\n        const T z=(b.back()==one ? one : inv(b.back()));\n\
    \        for(std::size_t i=q.size();i-- >0;){\n            q[i]=a.back()*z;\n\
    \            for(std::size_t j=0;j+1<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];\n \
    \           a.pop_back();\n        }\n        trim(a);\n        return std::pair{std::move(q),std::move(a)};\n\
    \    };\n    const auto gcd=[&](std::vector<T> a,std::vector<T> b){\n        while(!b.empty()){\n\
    \            auto r=div(std::move(a),b).second;\n            a=std::move(b);b=std::move(r);\n\
    \        }\n        const T z=inv(a.back());\n        for(auto& x:a)x=x*z;\n \
    \       return a;\n    };\n    const auto exact=[&](std::vector<T> a,const std::vector<T>&\
    \ b){\n        auto [q,r]=div(std::move(a),b);\n        if(!r.empty())throw std::invalid_argument(\"\
    inexact division in squarefree decomposition\");\n        return q;\n    };\n\
    \    std::size_t multiplier=1;\n    while(f.size()>1){\n        std::vector<T>\
    \ derivative(f.size()-1,zero);\n        T i_ring=one;\n        for(std::size_t\
    \ i=1;i<f.size();++i){\n            derivative[i-1]=f[i]*i_ring;i_ring=i_ring+one;\n\
    \        }\n        trim(derivative);\n        auto common=gcd(f,std::move(derivative));\n\
    \        auto w=exact(std::move(f),common);\n        for(std::size_t i=1;w.size()>1;++i){\n\
    \            auto y=gcd(w,common);\n            auto z=exact(std::move(w),y);\n\
    \            if(z.size()>1)result.factors.emplace_back(std::move(z),i*multiplier);\n\
    \            common=exact(std::move(common),y);\n            w=std::move(y);\n\
    \        }\n        if(common.size()<=1)break;\n        std::vector<T> next((common.size()-1)/p+1,zero);\n\
    \        for(std::size_t i=0;i<common.size();++i){\n            if(i%p==0)next[i/p]=frobenius_root(common[i]);\n\
    \            else if(!(common[i]==zero))throw std::invalid_argument(\"wrong field\
    \ characteristic\");\n        }\n        trim(next);\n        if(next.empty())throw\
    \ std::invalid_argument(\"invalid Frobenius root\");\n        multiplier*=p;\n\
    \        f=std::move(next);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/SquarefreePolynomial.hpp
  requiredBy:
  - tests/daily_series_and_factorization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/SquarefreePolynomial.hpp
layout: document
title: "\u6709\u9650\u6A19\u6570\u3067\u306E\u591A\u9805\u5F0F\u306E\u5E73\u65B9\u56E0\
  \u5B50\u5206\u89E3"
---

正の素標数を持つ完全体上の非零多項式に対して、重根を持たない因子と、その因子の重複度を求める。

## API

- `eez::daily::squarefree_polynomial(f,p,zero,one,inv,frobenius_root)`：低次順の係数列を受け取り、`leading` と `factors` を返す。$f=\mathrm{leading}\prod_i g_i^{m_i}$ で、各 `factors` 要素はモニックな因子 $g_i$ の係数列と重複度 $m_i$ の組。
- 異なる組の因子は互いに素。同じ重複度の既約因子は1つにまとめ、既約因子までは分解しない。組の重複度順は保証しない。
- `inv` は非零元の逆元。`frobenius_root(a)` は $b^p=a$ となる元を返し、$a=0$ にも対応すること。素体では後者は恒等写像。
- $p$ が実際の体の素標数であることは呼び出し側の条件。$p<2$ は `invalid_argument` だが、素数判定はしない。
- 最高次数側の零は無視。$f=0$ は `invalid_argument`。非零定数では `leading` がその定数で、因子列は空。

## 計算量

導関数との最大公約数を繰り返し取り、導関数が零の残りには Frobenius 逆写像を適用する。最高次数側の零を除いた係数列の長さを $N$ とする。単純な長除算による上界は $O(N^3)$ 体演算、$O(N)$ 領域（入力の正規化は別）。逆 Frobenius の呼び出しは $O(N)$ 回。非零定数では逆 Frobenius を呼ばない。

~~~cpp
#include "daily/fps/SquarefreePolynomial.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<2>;
    auto f=eez::daily::squarefree_polynomial(
        std::vector<F>{1,0,1},2,F{0},F{1},[](F x){return x.inv();},[](F x){return x;});
    assert(f.factors.size()==1 && f.factors[0].second==2 && f.factors[0].first.size()==2);
}
~~~
