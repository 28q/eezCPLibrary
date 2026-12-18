---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_integer_and_sparse_tools.cpp
    title: tests/daily_integer_and_sparse_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/SparsePolynomial.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass SparsePolynomial {\npublic:\n\
    \    using U=std::uint64_t;\n    using Term=std::pair<U,T>;\nprivate:\n    T zero_,one_;\n\
    \    std::vector<Term> terms_;\n    T pow(T x,U e) const {\n        T q=one_;\n\
    \        while(e){\n            if(e&1)q=q*x;\n            e>>=1;\n          \
    \  if(e)x=x*x;\n        }\n        return q;\n    }\npublic:\n    SparsePolynomial(std::vector<Term>\
    \ terms,const T& zero,const T& one)\n        :zero_(zero),one_(one) {\n      \
    \  std::sort(terms.begin(),terms.end(),[](const Term& a,const Term& b){return\
    \ a.first<b.first;});\n        for(std::size_t i=0;i<terms.size();){\n       \
    \     const U degree=terms[i].first;\n            T sum=std::move(terms[i].second);\n\
    \            for(++i;i<terms.size()&&terms[i].first==degree;++i)sum=sum+terms[i].second;\n\
    \            if(!(sum==zero_))terms_.emplace_back(degree,std::move(sum));\n  \
    \      }\n    }\n    const std::vector<Term>& terms() const{return terms_;}\n\
    \    T evaluate(const T& x) const {\n        if(terms_.empty())return zero_;\n\
    \        T a=terms_.back().second;\n        for(auto i=terms_.size()-1;i-- >0;)\n\
    \            a=a*pow(x,terms_[i+1].first-terms_[i].first)+terms_[i].second;\n\
    \        return a*pow(x,terms_[0].first);\n    }\n    SparsePolynomial multiply(const\
    \ SparsePolynomial& b,std::optional<U> max_degree={}) const {\n        SparsePolynomial\
    \ out({},zero_,one_);\n        if(terms_.empty()||b.terms_.empty())return out;\n\
    \        const auto& small=terms_.size()<=b.terms_.size()?terms_:b.terms_;\n \
    \       const auto& large=terms_.size()<=b.terms_.size()?b.terms_:terms_;\n  \
    \      const U cap=max_degree.value_or(std::numeric_limits<U>::max());\n     \
    \   if(!max_degree&&small.back().first>cap-large.back().first)\n            throw\
    \ std::overflow_error(\"sparse polynomial degree overflow\");\n        struct\
    \ Cursor{U degree;std::size_t i,j;};\n        const auto later=[](const Cursor&\
    \ a,const Cursor& b){return a.degree>b.degree;};\n        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)>\
    \ q(later);\n        // Each row i contributes the increasing stream deg(small[i])+deg(large[j]).\n\
    \        const auto enter=[&](std::size_t i,std::size_t j){\n            if(j<large.size()&&small[i].first<=cap&&large[j].first<=cap-small[i].first)\n\
    \                q.push({small[i].first+large[j].first,i,j});\n        };\n  \
    \      for(std::size_t i=0;i<small.size();++i)enter(i,0);\n        while(!q.empty()){\n\
    \            const U e=q.top().degree;\n            T sum=zero_;\n           \
    \ do{\n                const auto r=q.top();q.pop();\n                sum=sum+small[r.i].second*large[r.j].second;\n\
    \                enter(r.i,r.j+1);\n            }while(!q.empty()&&q.top().degree==e);\n\
    \            if(!(sum==zero_))out.terms_.emplace_back(e,std::move(sum));\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass SparsePolynomial {\npublic:\n    using U=std::uint64_t;\n    using\
    \ Term=std::pair<U,T>;\nprivate:\n    T zero_,one_;\n    std::vector<Term> terms_;\n\
    \    T pow(T x,U e) const {\n        T q=one_;\n        while(e){\n          \
    \  if(e&1)q=q*x;\n            e>>=1;\n            if(e)x=x*x;\n        }\n   \
    \     return q;\n    }\npublic:\n    SparsePolynomial(std::vector<Term> terms,const\
    \ T& zero,const T& one)\n        :zero_(zero),one_(one) {\n        std::sort(terms.begin(),terms.end(),[](const\
    \ Term& a,const Term& b){return a.first<b.first;});\n        for(std::size_t i=0;i<terms.size();){\n\
    \            const U degree=terms[i].first;\n            T sum=std::move(terms[i].second);\n\
    \            for(++i;i<terms.size()&&terms[i].first==degree;++i)sum=sum+terms[i].second;\n\
    \            if(!(sum==zero_))terms_.emplace_back(degree,std::move(sum));\n  \
    \      }\n    }\n    const std::vector<Term>& terms() const{return terms_;}\n\
    \    T evaluate(const T& x) const {\n        if(terms_.empty())return zero_;\n\
    \        T a=terms_.back().second;\n        for(auto i=terms_.size()-1;i-- >0;)\n\
    \            a=a*pow(x,terms_[i+1].first-terms_[i].first)+terms_[i].second;\n\
    \        return a*pow(x,terms_[0].first);\n    }\n    SparsePolynomial multiply(const\
    \ SparsePolynomial& b,std::optional<U> max_degree={}) const {\n        SparsePolynomial\
    \ out({},zero_,one_);\n        if(terms_.empty()||b.terms_.empty())return out;\n\
    \        const auto& small=terms_.size()<=b.terms_.size()?terms_:b.terms_;\n \
    \       const auto& large=terms_.size()<=b.terms_.size()?b.terms_:terms_;\n  \
    \      const U cap=max_degree.value_or(std::numeric_limits<U>::max());\n     \
    \   if(!max_degree&&small.back().first>cap-large.back().first)\n            throw\
    \ std::overflow_error(\"sparse polynomial degree overflow\");\n        struct\
    \ Cursor{U degree;std::size_t i,j;};\n        const auto later=[](const Cursor&\
    \ a,const Cursor& b){return a.degree>b.degree;};\n        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)>\
    \ q(later);\n        // Each row i contributes the increasing stream deg(small[i])+deg(large[j]).\n\
    \        const auto enter=[&](std::size_t i,std::size_t j){\n            if(j<large.size()&&small[i].first<=cap&&large[j].first<=cap-small[i].first)\n\
    \                q.push({small[i].first+large[j].first,i,j});\n        };\n  \
    \      for(std::size_t i=0;i<small.size();++i)enter(i,0);\n        while(!q.empty()){\n\
    \            const U e=q.top().degree;\n            T sum=zero_;\n           \
    \ do{\n                const auto r=q.top();q.pop();\n                sum=sum+small[r.i].second*large[r.j].second;\n\
    \                enter(r.i,r.j+1);\n            }while(!q.empty()&&q.top().degree==e);\n\
    \            if(!(sum==zero_))out.terms_.emplace_back(e,std::move(sum));\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/SparsePolynomial.hpp
  requiredBy:
  - tests/daily_integer_and_sparse_tools.cpp
  timestamp: '2026-12-19 02:23:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/SparsePolynomial.hpp
layout: document
title: "\u5DE8\u5927\u6307\u6570\u3092\u542B\u3080\u758E\u591A\u9805\u5F0F"
---

指数と係数の組で与えられる疎多項式に対して、値の評価と、必要な次数までの多項式積を求める。

## API

- `SparsePolynomial<T>(terms,zero,one)`：可換環の係数と符号なし64ビット指数。重複指数を足し、零係数は除く。
- `terms()` は指数昇順の組を返す。`evaluate(x)` は指数の差を累乗するHorner法。
- `a.multiply(b,max_degree)` は指定次数を超える項を捨てる。上限なしで指数和が64ビットを超える場合は例外。

## 計算量

項数を $N,M$ とする。評価は $O(N\log(E+1)+N)$（$E$ は最大指数）。積は次数以下にある組の数を $L$ として $O((L+S)\log(S+1))$（$S=\min(N,M)$）、一時領域は $O(S)$。

~~~cpp
#include "daily/fps/SparsePolynomial.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::pair<std::uint64_t,F>> a;
    a.emplace_back(0,1);a.emplace_back(1000000000000ULL,2);
    const eez::daily::SparsePolynomial<F> p(a,0,1);
    const auto q=p.multiply(p,1000000000000ULL);
    assert(q.terms().size()==2 && q.terms()[1].second==F(4));
}
~~~
