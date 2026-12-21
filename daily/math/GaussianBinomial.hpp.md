---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_q_binomial_and_krylov.cpp
    title: tests/daily_q_binomial_and_krylov.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianBinomial.hpp
  bundledCode: "#line 2 \"daily/math/GaussianBinomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstd::vector<T> gaussian_binomial_row(std::size_t n,std::size_t max_k,const\
    \ T& q,\n                                     const T& zero,const T& one) {\n\
    \    if(n==std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    q-binomial row too large\");\n    const auto k=std::min(n,max_k);\n    std::vector<T>\
    \ row(k+1,zero), powers(k+1,one);\n    for(std::size_t i=1;i<=k;++i)powers[i]=powers[i-1]*q;\n\
    \    row[0]=one;\n    for(std::size_t i=1;i<=n;++i)\n        for(auto j=std::min(k,i);j>0;--j)row[j]=row[j-1]+powers[j]*row[j];\n\
    \    return row;\n}\n\nclass GaussianBinomialPrime {\n    using U=std::uint32_t;\n\
    \    using W=std::uint64_t;\n    U p_,q_;\n    std::size_t limit_,order_=0;\n\
    \    std::vector<U> f_,fi_,ordinary_,ordinary_inverse_;\n    U mul(U a,U b) const\
    \ { return W(a)*b%p_; }\n    U unit_term(U r) const { return r > 1 ? U(W(p_)+1-r)\
    \ : U(1-r); }\n    U pow(U x,U k) const {\n        U r=1;\n        for(;k;k>>=1,x=mul(x,x))if(k&1)r=mul(r,x);\n\
    \        return r;\n    }\n    static bool prime(U x) {\n        if(x<2)return\
    \ false;\n        for(U d=2;d<=x/d;++d)if(x%d==0)return false;\n        return\
    \ true;\n    }\n    U ordinary(std::size_t n,std::size_t k) const {\n        U\
    \ result=1;\n        while(k) {\n            const auto a=n%p_,b=k%p_;\n     \
    \       if(b>a)return 0;\n            result=mul(result,mul(ordinary_[a],mul(ordinary_inverse_[b],ordinary_inverse_[a-b])));\n\
    \            n/=p_;k/=p_;\n        }\n        return result;\n    }\npublic:\n\
    \    GaussianBinomialPrime(U prime_modulus,U q,std::size_t limit)\n        :p_(prime_modulus),q_(0),limit_(limit)\
    \ {\n        if(!prime(p_))throw std::invalid_argument(\"q-binomial requires a\
    \ prime modulus\");\n        if(limit_>=std::vector<U>().max_size())throw std::length_error(\"\
    q-binomial table too large\");\n        q_=q%p_;\n        if(q_==0)return;\n \
    \       if(q_==1)order_=1;\n        else {\n            f_.push_back(1);\n   \
    \         U last=1;\n            for(std::size_t i=1;i<=limit_;++i) {\n      \
    \          const U v=mul(last,q_);\n                if(v==1){order_=i;break;}\n\
    \                f_.push_back(mul(f_.back(),unit_term(v)));\n                last=v;\n\
    \            }\n            fi_.resize(f_.size());\n            fi_.back()=pow(f_.back(),p_-2);\n\
    \            const U iq=pow(q_,p_-2);\n            for(std::size_t i=f_.size()-1;i>0;--i,last=mul(last,iq))\n\
    \                fi_[i-1]=mul(fi_[i],unit_term(last));\n        }\n        if(order_){\n\
    \            const auto top=std::min(limit_/order_,std::size_t(p_-1));\n     \
    \       ordinary_.resize(top+1,1);ordinary_inverse_.resize(top+1,1);\n       \
    \     for(std::size_t i=1;i<=top;++i)ordinary_[i]=mul(ordinary_[i-1],U(i));\n\
    \            ordinary_inverse_[top]=pow(ordinary_[top],p_-2);\n            for(std::size_t\
    \ i=top;i>0;--i)ordinary_inverse_[i-1]=mul(ordinary_inverse_[i],U(i));\n     \
    \   }\n    }\n    U choose(std::size_t n,std::size_t k) const {\n        if(n>limit_)throw\
    \ std::out_of_range(\"q-binomial exceeds table length\");\n        if(k>n)return\
    \ 0;\n        if(q_==0)return 1;\n        if(q_==1)return ordinary(n,k);\n   \
    \     U upper=1;\n        if(order_){\n            upper=ordinary(n/order_,k/order_);\n\
    \            n%=order_;k%=order_;\n            if(k>n)return 0;\n        }\n \
    \       return mul(upper,mul(f_[n],mul(fi_[k],fi_[n-k])));\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianBinomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\n\
    std::vector<T> gaussian_binomial_row(std::size_t n,std::size_t max_k,const T&\
    \ q,\n                                     const T& zero,const T& one) {\n   \
    \ if(n==std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    q-binomial row too large\");\n    const auto k=std::min(n,max_k);\n    std::vector<T>\
    \ row(k+1,zero), powers(k+1,one);\n    for(std::size_t i=1;i<=k;++i)powers[i]=powers[i-1]*q;\n\
    \    row[0]=one;\n    for(std::size_t i=1;i<=n;++i)\n        for(auto j=std::min(k,i);j>0;--j)row[j]=row[j-1]+powers[j]*row[j];\n\
    \    return row;\n}\n\nclass GaussianBinomialPrime {\n    using U=std::uint32_t;\n\
    \    using W=std::uint64_t;\n    U p_,q_;\n    std::size_t limit_,order_=0;\n\
    \    std::vector<U> f_,fi_,ordinary_,ordinary_inverse_;\n    U mul(U a,U b) const\
    \ { return W(a)*b%p_; }\n    U unit_term(U r) const { return r > 1 ? U(W(p_)+1-r)\
    \ : U(1-r); }\n    U pow(U x,U k) const {\n        U r=1;\n        for(;k;k>>=1,x=mul(x,x))if(k&1)r=mul(r,x);\n\
    \        return r;\n    }\n    static bool prime(U x) {\n        if(x<2)return\
    \ false;\n        for(U d=2;d<=x/d;++d)if(x%d==0)return false;\n        return\
    \ true;\n    }\n    U ordinary(std::size_t n,std::size_t k) const {\n        U\
    \ result=1;\n        while(k) {\n            const auto a=n%p_,b=k%p_;\n     \
    \       if(b>a)return 0;\n            result=mul(result,mul(ordinary_[a],mul(ordinary_inverse_[b],ordinary_inverse_[a-b])));\n\
    \            n/=p_;k/=p_;\n        }\n        return result;\n    }\npublic:\n\
    \    GaussianBinomialPrime(U prime_modulus,U q,std::size_t limit)\n        :p_(prime_modulus),q_(0),limit_(limit)\
    \ {\n        if(!prime(p_))throw std::invalid_argument(\"q-binomial requires a\
    \ prime modulus\");\n        if(limit_>=std::vector<U>().max_size())throw std::length_error(\"\
    q-binomial table too large\");\n        q_=q%p_;\n        if(q_==0)return;\n \
    \       if(q_==1)order_=1;\n        else {\n            f_.push_back(1);\n   \
    \         U last=1;\n            for(std::size_t i=1;i<=limit_;++i) {\n      \
    \          const U v=mul(last,q_);\n                if(v==1){order_=i;break;}\n\
    \                f_.push_back(mul(f_.back(),unit_term(v)));\n                last=v;\n\
    \            }\n            fi_.resize(f_.size());\n            fi_.back()=pow(f_.back(),p_-2);\n\
    \            const U iq=pow(q_,p_-2);\n            for(std::size_t i=f_.size()-1;i>0;--i,last=mul(last,iq))\n\
    \                fi_[i-1]=mul(fi_[i],unit_term(last));\n        }\n        if(order_){\n\
    \            const auto top=std::min(limit_/order_,std::size_t(p_-1));\n     \
    \       ordinary_.resize(top+1,1);ordinary_inverse_.resize(top+1,1);\n       \
    \     for(std::size_t i=1;i<=top;++i)ordinary_[i]=mul(ordinary_[i-1],U(i));\n\
    \            ordinary_inverse_[top]=pow(ordinary_[top],p_-2);\n            for(std::size_t\
    \ i=top;i>0;--i)ordinary_inverse_[i-1]=mul(ordinary_inverse_[i],U(i));\n     \
    \   }\n    }\n    U choose(std::size_t n,std::size_t k) const {\n        if(n>limit_)throw\
    \ std::out_of_range(\"q-binomial exceeds table length\");\n        if(k>n)return\
    \ 0;\n        if(q_==0)return 1;\n        if(q_==1)return ordinary(n,k);\n   \
    \     U upper=1;\n        if(order_){\n            upper=ordinary(n/order_,k/order_);\n\
    \            n%=order_;k%=order_;\n            if(k>n)return 0;\n        }\n \
    \       return mul(upper,mul(f_[n],mul(fi_[k],fi_[n-k])));\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/GaussianBinomial.hpp
  requiredBy:
  - tests/daily_q_binomial_and_krylov.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
documentation_of: daily/math/GaussianBinomial.hpp
layout: document
title: "\u30AC\u30A6\u30B9\u4E8C\u9805\u4FC2\u6570"
---

$n,k,q$ に対してガウス二項係数 $\binom{n}{k}_q$ を求める。素数冪 $q$ に対して、これは位数 $q$ の有限体上の $n$ 次元空間に含まれる $k$ 次元部分空間の個数に等しい。

## API

- `eez::daily::gaussian_binomial_row(n,k,q,zero,one)`：同じ $n$ に対し、添字 $0$ から $\min(n,k)$ までを返す。任意の環で扱え、除算はしない。
- `eez::daily::GaussianBinomialPrime(p,q,N)`：$p$ は `uint32_t` の素数で、合成数や $p<2$ は `invalid_argument`。$q$ は法 $p$ に還元する。
- `choose(n,k)`：固定した $q$ で $n\le N$ の値を法 $p$ で返す。$n>N$ は `out_of_range`、範囲内で $k>n$ なら0。
- 法 $p$ で $q=0$ のとき、$k\le n$ なら1。$q=1$ のときは通常の二項係数になる。一般の非零 $q$ では乗法位数を使い、必要に応じて Lucas 則で計算する。

## 計算量

1行の出力長を $L$ とすると、時間 $O(nL)$、領域 $O(L)$。素数版は $O(N+\sqrt p)$ 前計算、$O(N)$ 領域。照会は $n$ の $p$ 進桁数に比例する時間で、位数で分けたあと通常の Lucas 則を使う。

~~~cpp
#include "daily/math/GaussianBinomial.hpp"
#include <cassert>
int main() {
    eez::daily::GaussianBinomialPrime c(5,2,100);
    assert(c.choose(2,1)==3 && c.choose(4,1)==0 && c.choose(6,2)==1);
}
~~~
