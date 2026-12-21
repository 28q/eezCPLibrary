---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dimer_svd_and_annealing.cpp
    title: tests/daily_dimer_svd_and_annealing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/MultipleUnionCounter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultipleUnionCounter.hpp
  bundledCode: "#line 2 \"daily/math/MultipleUnionCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MultipleUnionCounter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Sparse inclusion-exclusion for the union of positive\
    \ multiples.\ntemplate<class T>\nclass MultipleUnionCounter {\n    using U=std::uint64_t;\n\
    \    U limit_;\n    std::map<U,T> coeff_;\n\npublic:\n    MultipleUnionCounter(std::vector<U>\
    \ divisors,U max_query,std::size_t state_budget=100000)\n        : limit_(max_query)\
    \ {\n        if(!state_budget) throw std::invalid_argument(\"multiple union budget\
    \ must be positive\");\n        std::sort(divisors.begin(),divisors.end());\n\
    \        if(!divisors.empty() && !divisors.front()) throw std::invalid_argument(\"\
    divisor must be positive\");\n        const T zero{0};\n        std::vector<U>\
    \ kept;\n        for(const auto d:divisors) {\n            if(d>limit_) break;\n\
    \            if(std::any_of(kept.begin(),kept.end(),[&](U c){return d%c==0;}))\
    \ continue;\n            kept.push_back(d);\n            std::map<U,T> delta;\n\
    \            delta.emplace(d,T{1});\n            for(const auto& [l,w]:coeff_)\
    \ {\n                const auto a=l/std::gcd(l,d);\n                if(a>limit_/d)\
    \ continue;\n                auto [it,fresh]=delta.try_emplace(a*d,zero);\n  \
    \              (void)fresh;\n                it->second=it->second-w;\n      \
    \      }\n            for(const auto& [l,w]:delta) {\n                if(w==zero)\
    \ continue;\n                auto [it,fresh]=coeff_.try_emplace(l,zero);\n   \
    \             (void)fresh;\n                it->second=it->second+w;\n       \
    \         if(it->second==zero) coeff_.erase(it);\n            }\n            if(coeff_.size()>state_budget)\
    \ throw std::length_error(\"multiple union state budget exceeded\");\n       \
    \ }\n    }\n\n    std::size_t states() const { return coeff_.size(); }\n\n   \
    \ T count_leq(U x) const {\n        if(x>limit_) throw std::out_of_range(\"multiple\
    \ union query exceeds indexed bound\");\n        T result{0};\n        for(const\
    \ auto& [l,w]:coeff_) {\n            if(l>x) break;\n            result=result+w*T(x/l);\n\
    \        }\n        return result;\n    }\n\n    T sum_leq(U x) const {\n    \
    \    if(x>limit_) throw std::out_of_range(\"multiple union query exceeds indexed\
    \ bound\");\n        T result{0};\n        for(const auto& [l,w]:coeff_) {\n \
    \           if(l>x) break;\n            const auto q=x/l;\n            const T\
    \ triangular=q%2?T(q)*T(q/2+1):T(q/2)*(T(q)+T{1});\n            result=result+w*T(l)*triangular;\n\
    \        }\n        return result;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultipleUnionCounter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MultipleUnionCounter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Sparse inclusion-exclusion for the union of positive\
    \ multiples.\ntemplate<class T>\nclass MultipleUnionCounter {\n    using U=std::uint64_t;\n\
    \    U limit_;\n    std::map<U,T> coeff_;\n\npublic:\n    MultipleUnionCounter(std::vector<U>\
    \ divisors,U max_query,std::size_t state_budget=100000)\n        : limit_(max_query)\
    \ {\n        if(!state_budget) throw std::invalid_argument(\"multiple union budget\
    \ must be positive\");\n        std::sort(divisors.begin(),divisors.end());\n\
    \        if(!divisors.empty() && !divisors.front()) throw std::invalid_argument(\"\
    divisor must be positive\");\n        const T zero{0};\n        std::vector<U>\
    \ kept;\n        for(const auto d:divisors) {\n            if(d>limit_) break;\n\
    \            if(std::any_of(kept.begin(),kept.end(),[&](U c){return d%c==0;}))\
    \ continue;\n            kept.push_back(d);\n            std::map<U,T> delta;\n\
    \            delta.emplace(d,T{1});\n            for(const auto& [l,w]:coeff_)\
    \ {\n                const auto a=l/std::gcd(l,d);\n                if(a>limit_/d)\
    \ continue;\n                auto [it,fresh]=delta.try_emplace(a*d,zero);\n  \
    \              (void)fresh;\n                it->second=it->second-w;\n      \
    \      }\n            for(const auto& [l,w]:delta) {\n                if(w==zero)\
    \ continue;\n                auto [it,fresh]=coeff_.try_emplace(l,zero);\n   \
    \             (void)fresh;\n                it->second=it->second+w;\n       \
    \         if(it->second==zero) coeff_.erase(it);\n            }\n            if(coeff_.size()>state_budget)\
    \ throw std::length_error(\"multiple union state budget exceeded\");\n       \
    \ }\n    }\n\n    std::size_t states() const { return coeff_.size(); }\n\n   \
    \ T count_leq(U x) const {\n        if(x>limit_) throw std::out_of_range(\"multiple\
    \ union query exceeds indexed bound\");\n        T result{0};\n        for(const\
    \ auto& [l,w]:coeff_) {\n            if(l>x) break;\n            result=result+w*T(x/l);\n\
    \        }\n        return result;\n    }\n\n    T sum_leq(U x) const {\n    \
    \    if(x>limit_) throw std::out_of_range(\"multiple union query exceeds indexed\
    \ bound\");\n        T result{0};\n        for(const auto& [l,w]:coeff_) {\n \
    \           if(l>x) break;\n            const auto q=x/l;\n            const T\
    \ triangular=q%2?T(q)*T(q/2+1):T(q/2)*(T(q)+T{1});\n            result=result+w*T(l)*triangular;\n\
    \        }\n        return result;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/MultipleUnionCounter.hpp
  requiredBy:
  - tests/daily_dimer_svd_and_annealing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/MultipleUnionCounter.hpp
layout: document
title: "\u3044\u305A\u308C\u304B\u306E\u7D04\u6570\u3067\u5272\u308A\u5207\u308C\u308B\
  \u6574\u6570\u306E\u500B\u6570\u3068\u548C"
---

## 問題

正の約数候補と上限 \(X\) が与えられる。候補の少なくとも一つの倍数である正整数の個数と和を求める。

## API

`MultipleUnionCounter<T>(divisors,max_query[,state_budget]), count_leq(x), sum_leq(x)`

区間は $[1,x]$。$x=0$ なら個数・和とも0。照会上限を超える $x$ は `std::out_of_range`。
約数候補は `vector<uint64_t>`。候補0、または `state_budget=0` は `std::invalid_argument`。空の候補列は有効で、結果は常に0。
同値・冗長な約数を落としてから構築する。最小公倍数を作る際に上限を検査する。
係数と中間積は \(T\) に従う。固定幅整数では全中間値を収めるか剰余型を使う。\(S\) は最大の非零状態数で、各候補を処理した後の非零係数の件数が予算を超えると `std::length_error`。
`states()` は最終的に残った係数の件数。予算は一時的なメモリ使用量のバイト上限ではない。\(D\) は入力候補数。

## 計算量

$S\ge2$ では構築 $O(D^2+DS\log S)$、領域 $O(D+S)$、照会 $O(S)$。$S\le1$ では構築 $O(D^2)$、照会は定数時間。空の候補列は定数時間・領域。

## 使用例

~~~cpp
#include "daily/math/MultipleUnionCounter.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::MultipleUnionCounter<long long> index({2,3},100);
    assert(index.count_leq(6)==4 && index.sum_leq(6)==15);
}
~~~
