---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionTransforms.hpp
    title: "\u6709\u9650\u4F53\u62E1\u5927\u306E\u5171\u5F79\u30FB\u30C8\u30EC\u30FC\
      \u30B9\u30FB\u30CE\u30EB\u30E0\u30FB\u6700\u5C0F\u591A\u9805\u5F0F"
  - icon: ':warning:'
    path: tests/daily_q_binomial_and_krylov.cpp
    title: tests/daily_q_binomial_and_krylov.cpp
  - icon: ':warning:'
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/finite_extension_transforms.cpp
    title: tests/finite_extension_transforms.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixKrylov.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/MatrixKrylov.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nclass MatrixKrylov {\n    T zero_,one_;\n    std::size_t\
    \ dimension_;\n    std::vector<std::vector<T>> terms_;\n    std::vector<T> recurrence_;\n\
    \n    std::vector<T> reduce_product(const std::vector<T>& a,const std::vector<T>&\
    \ b) const {\n        const auto d=a.size();\n        std::vector<T> c(d+d-1,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<d;++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \        for(std::size_t i=c.size();i-- >d;) {\n            const T x=c[i];\n\
    \            for(std::size_t j=0;j<d;++j)c[i-d+j]=c[i-d+j]+x*recurrence_[j];\n\
    \        }\n        return std::vector<T>(c.begin(),c.begin()+d);\n    }\npublic:\n\
    \    template<class Apply,class Inverse>\n    MatrixKrylov(std::span<const T>\
    \ start,const T& zero,const T& one,Apply apply,Inverse inv)\n        :zero_(zero),one_(one),dimension_(start.size())\
    \ {\n        const auto n=dimension_;\n        if(n>std::numeric_limits<std::size_t>::max()/2)\n\
    \            throw std::length_error(\"Krylov dimension too large\");\n      \
    \  std::vector<std::vector<T>> basis(n),proof(n);\n        std::vector<T> current(start.begin(),start.end());\n\
    \        for(std::size_t k=0;k<=n;++k){\n            auto r=current;\n       \
    \     std::vector<T> c(k+1,zero_);\n            c[k]=one_;\n            for(std::size_t\
    \ j=0;j<n;++j)\n                if(!basis[j].empty()&&!(r[j]==zero_)) {\n    \
    \                const T t=r[j];\n                    for(std::size_t i=j;i<n;++i)r[i]=r[i]-t*basis[j][i];\n\
    \                    for(std::size_t i=0;i<proof[j].size();++i)c[i]=c[i]-t*proof[j][i];\n\
    \                }\n            std::size_t j=0;\n            while(j<n&&r[j]==zero_)++j;\n\
    \            if(j==n) {\n                for(std::size_t i=0;i<k;++i)recurrence_.push_back(zero_-c[i]);\n\
    \                return;\n            }\n            const T scale=inv(r[j]);\n\
    \            for(std::size_t i=j;i<n;++i)r[i]=r[i]*scale;\n            for(auto&\
    \ t:c)t=t*scale;\n            basis[j]=std::move(r);\n            proof[j]=std::move(c);\n\
    \            terms_.push_back(std::move(current));\n            current=apply(std::span<const\
    \ T>(terms_.back()));\n            if(current.size()!=n)throw std::invalid_argument(\"\
    Krylov map dimension\");\n        }\n        throw std::invalid_argument(\"Krylov\
    \ requires a linear map over an exact field\");\n    }\n    const std::vector<T>&\
    \ recurrence() const { return recurrence_; }\n    std::vector<T> power(std::uint64_t\
    \ k) const {\n        const auto d=terms_.size();\n        if(!d)return std::vector<T>(dimension_,zero_);\n\
    \        if(k<d)return terms_[k];\n        std::vector<T> p(d,zero_),q(d,zero_);\n\
    \        p[0]=one_;\n        if(d==1)q[0]=recurrence_[0];else q[1]=one_;\n   \
    \     while(k){\n            if(k&1)p=reduce_product(p,q);\n            k>>=1;\n\
    \            if(k)q=reduce_product(q,q);\n        }\n        std::vector<T> result(dimension_,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<dimension_;++j)result[j]=result[j]+p[i]*terms_[i][j];\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixKrylov.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nclass MatrixKrylov {\n    T zero_,one_;\n    std::size_t\
    \ dimension_;\n    std::vector<std::vector<T>> terms_;\n    std::vector<T> recurrence_;\n\
    \n    std::vector<T> reduce_product(const std::vector<T>& a,const std::vector<T>&\
    \ b) const {\n        const auto d=a.size();\n        std::vector<T> c(d+d-1,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<d;++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \        for(std::size_t i=c.size();i-- >d;) {\n            const T x=c[i];\n\
    \            for(std::size_t j=0;j<d;++j)c[i-d+j]=c[i-d+j]+x*recurrence_[j];\n\
    \        }\n        return std::vector<T>(c.begin(),c.begin()+d);\n    }\npublic:\n\
    \    template<class Apply,class Inverse>\n    MatrixKrylov(std::span<const T>\
    \ start,const T& zero,const T& one,Apply apply,Inverse inv)\n        :zero_(zero),one_(one),dimension_(start.size())\
    \ {\n        const auto n=dimension_;\n        if(n>std::numeric_limits<std::size_t>::max()/2)\n\
    \            throw std::length_error(\"Krylov dimension too large\");\n      \
    \  std::vector<std::vector<T>> basis(n),proof(n);\n        std::vector<T> current(start.begin(),start.end());\n\
    \        for(std::size_t k=0;k<=n;++k){\n            auto r=current;\n       \
    \     std::vector<T> c(k+1,zero_);\n            c[k]=one_;\n            for(std::size_t\
    \ j=0;j<n;++j)\n                if(!basis[j].empty()&&!(r[j]==zero_)) {\n    \
    \                const T t=r[j];\n                    for(std::size_t i=j;i<n;++i)r[i]=r[i]-t*basis[j][i];\n\
    \                    for(std::size_t i=0;i<proof[j].size();++i)c[i]=c[i]-t*proof[j][i];\n\
    \                }\n            std::size_t j=0;\n            while(j<n&&r[j]==zero_)++j;\n\
    \            if(j==n) {\n                for(std::size_t i=0;i<k;++i)recurrence_.push_back(zero_-c[i]);\n\
    \                return;\n            }\n            const T scale=inv(r[j]);\n\
    \            for(std::size_t i=j;i<n;++i)r[i]=r[i]*scale;\n            for(auto&\
    \ t:c)t=t*scale;\n            basis[j]=std::move(r);\n            proof[j]=std::move(c);\n\
    \            terms_.push_back(std::move(current));\n            current=apply(std::span<const\
    \ T>(terms_.back()));\n            if(current.size()!=n)throw std::invalid_argument(\"\
    Krylov map dimension\");\n        }\n        throw std::invalid_argument(\"Krylov\
    \ requires a linear map over an exact field\");\n    }\n    const std::vector<T>&\
    \ recurrence() const { return recurrence_; }\n    std::vector<T> power(std::uint64_t\
    \ k) const {\n        const auto d=terms_.size();\n        if(!d)return std::vector<T>(dimension_,zero_);\n\
    \        if(k<d)return terms_[k];\n        std::vector<T> p(d,zero_),q(d,zero_);\n\
    \        p[0]=one_;\n        if(d==1)q[0]=recurrence_[0];else q[1]=one_;\n   \
    \     while(k){\n            if(k&1)p=reduce_product(p,q);\n            k>>=1;\n\
    \            if(k)q=reduce_product(q,q);\n        }\n        std::vector<T> result(dimension_,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<dimension_;++j)result[j]=result[j]+p[i]*terms_[i][j];\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/MatrixKrylov.hpp
  requiredBy:
  - daily/math/FieldExtension.hpp
  - daily/math/FiniteExtensionTransforms.hpp
  - tests/daily_q_binomial_and_krylov.cpp
  - tests/field_extensions_interop.cpp
  - tests/unified_field_extension.cpp
  - tests/finite_extension_transforms.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/MatrixKrylov.hpp
layout: document
title: "\u7DDA\u5F62\u5199\u50CF\u306EKrylov\u5217\u3068\u30D9\u30AF\u30C8\u30EB\u7D2F\
  \u4E57"
---

体上の線形写像 $A$ と初期ベクトル $v$ に対して、列 $v,Av,A^2v,\dots$ の最小の一次漸化式を求める。また、指定した指数 $k$ の $A^kv$ を求める。

## API

- `MatrixKrylov<T>(start,zero,one,apply,inv)`：`apply(span<const T>)` は $A$ を1回適用したベクトルを返す。結果の長さが初期ベクトルと異なれば `std::invalid_argument`。
  `inv` は非零ピボットの逆元そのものを返す。写像が線形であることや逆元の正しさを完全には検査しない。
- `recurrence()`：$A^dv=\sum_{i=0}^{d-1}c_iA^iv$ の係数列 $c$ の参照を返す。次数は別の返り値ではなく、列の長さ $d$。
- `power(k)`：$A^kv$。$k$ は符号なし64ビット。初期ベクトルが零なら `apply` は呼ばれず、係数列は空で各累乗結果は零ベクトル。$k<d$ では構築済みの項をコピーして返す。
- 核へのランダム射影を使わず、ベクトル全体を行消去する。体上の完全な線形演算が必要。

## 計算量

次元を $N$、列の最小次数を $d>0$ とする。構築は写像を $d$ 回適用し、そのほかに $O(Nd^2)$ 体演算。$k\ge2$ の照会は $O(d^2\log k+Nd)$、領域は $O(Nd)$。$k\le1$ の照会には $O(Nd)$、零ベクトルから始まる場合には構築・照会とも $O(N)$。

~~~cpp
#include "daily/linear-algebra/MatrixKrylov.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const std::vector<F> start{1,0};
    eez::daily::MatrixKrylov<F> k(start,0,1,[](std::span<const F> x){
        return std::vector<F>{x[0]+x[1],x[0]};
    },[](F x){return x.inv();});
    assert(k.recurrence().size()==2 && k.power(9)[0]==F{55});
}
~~~
