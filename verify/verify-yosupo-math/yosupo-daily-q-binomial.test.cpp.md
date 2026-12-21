---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/GaussianBinomial.hpp
    title: "\u30AC\u30A6\u30B9\u4E8C\u9805\u4FC2\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod
    links:
    - https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod\"\
    \n#line 2 \"daily/math/GaussianBinomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp\"\
    \n#include <iostream>\n#include <utility>\n#line 8 \"verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::uint32_t t,p,q;\n    if(!(std::cin>>t>>p>>q)) return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ a(t);\n    std::uint32_t n=0;\n    for(auto& [r,k]:a){std::cin>>r>>k;n=std::max(n,r);}\n\
    \    const eez::daily::GaussianBinomialPrime table(p,q,n);\n    for(auto[r,k]:a)std::cout<<table.choose(r,k)<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod\"\
    \n#include \"../../daily/math/GaussianBinomial.hpp\"\n#include <algorithm>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <utility>\n#include <vector>\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::uint32_t\
    \ t,p,q;\n    if(!(std::cin>>t>>p>>q)) return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ a(t);\n    std::uint32_t n=0;\n    for(auto& [r,k]:a){std::cin>>r>>k;n=std::max(n,r);}\n\
    \    const eez::daily::GaussianBinomialPrime table(p,q,n);\n    for(auto[r,k]:a)std::cout<<table.choose(r,k)<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/math/GaussianBinomial.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-q-binomial.test.cpp
---
