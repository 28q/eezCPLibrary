---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/CombinationIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::uint64_t>\
    \ bounded_binomial_count(\n    std::uint64_t n,std::uint64_t k,std::uint64_t cap=std::numeric_limits<std::uint64_t>::max())\
    \ {\n    using U=std::uint64_t;\n    if(k>n)return U{0};\n    if(!cap)return std::nullopt;\n\
    \    k=std::min(k,n-k);\n    U v=1;\n    for(U i=1;i<=k;++i){\n        const U\
    \ top=n-k+i,g=std::gcd(top,i);\n        // After common factors are removed, validity\
    \ of the binomial recurrence\n        // implies that i/g divides the previous\
    \ coefficient exactly.\n        v/=i/g;\n        if(v>cap/(top/g))return std::nullopt;\n\
    \        v*=top/g;\n    }\n    return v;\n}\n\ninline std::optional<std::uint64_t>\
    \ colex_combination_rank(\n    std::uint64_t n,std::span<const std::uint64_t>\
    \ a) {\n    using U=std::uint64_t;\n    U rank=0;\n    bool overflow=false;\n\
    \    for(std::size_t i=0;i<a.size();++i){\n        if(a[i]>=n||(i&&a[i-1]>=a[i]))throw\
    \ std::invalid_argument(\"combination must be sorted and distinct\");\n      \
    \  if(overflow)continue;\n        const auto term=bounded_binomial_count(a[i],i+1,std::numeric_limits<U>::max()-rank);\n\
    \        if(!term)overflow=true;\n        else rank+=*term;\n    }\n    return\
    \ overflow?std::nullopt:std::optional<U>(rank);\n}\ninline std::optional<std::vector<std::uint64_t>>\
    \ colex_combination_unrank(\n    std::uint64_t n,std::uint64_t k,std::uint64_t\
    \ rank) {\n    using U=std::uint64_t;\n    if(bounded_binomial_count(n,k,rank))return\
    \ std::nullopt;\n    if(k>std::vector<U>().max_size())throw std::length_error(\"\
    combination output too large\");\n    std::vector<U> ans(static_cast<std::size_t>(k));\n\
    \    for(U i=k;i>0;--i){\n        U l=i-1,r=n-1;\n        while(l<r){\n      \
    \      const U mid=l+(r-l+1)/2;\n            if(bounded_binomial_count(mid,i,rank))l=mid;\n\
    \            else r=mid-1;\n        }\n        rank-=*bounded_binomial_count(l,i,rank);\n\
    \        ans[i-1]=l;\n        n=l;\n    }\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::uint64_t>\
    \ bounded_binomial_count(\n    std::uint64_t n,std::uint64_t k,std::uint64_t cap=std::numeric_limits<std::uint64_t>::max())\
    \ {\n    using U=std::uint64_t;\n    if(k>n)return U{0};\n    if(!cap)return std::nullopt;\n\
    \    k=std::min(k,n-k);\n    U v=1;\n    for(U i=1;i<=k;++i){\n        const U\
    \ top=n-k+i,g=std::gcd(top,i);\n        // After common factors are removed, validity\
    \ of the binomial recurrence\n        // implies that i/g divides the previous\
    \ coefficient exactly.\n        v/=i/g;\n        if(v>cap/(top/g))return std::nullopt;\n\
    \        v*=top/g;\n    }\n    return v;\n}\n\ninline std::optional<std::uint64_t>\
    \ colex_combination_rank(\n    std::uint64_t n,std::span<const std::uint64_t>\
    \ a) {\n    using U=std::uint64_t;\n    U rank=0;\n    bool overflow=false;\n\
    \    for(std::size_t i=0;i<a.size();++i){\n        if(a[i]>=n||(i&&a[i-1]>=a[i]))throw\
    \ std::invalid_argument(\"combination must be sorted and distinct\");\n      \
    \  if(overflow)continue;\n        const auto term=bounded_binomial_count(a[i],i+1,std::numeric_limits<U>::max()-rank);\n\
    \        if(!term)overflow=true;\n        else rank+=*term;\n    }\n    return\
    \ overflow?std::nullopt:std::optional<U>(rank);\n}\ninline std::optional<std::vector<std::uint64_t>>\
    \ colex_combination_unrank(\n    std::uint64_t n,std::uint64_t k,std::uint64_t\
    \ rank) {\n    using U=std::uint64_t;\n    if(bounded_binomial_count(n,k,rank))return\
    \ std::nullopt;\n    if(k>std::vector<U>().max_size())throw std::length_error(\"\
    combination output too large\");\n    std::vector<U> ans(static_cast<std::size_t>(k));\n\
    \    for(U i=k;i>0;--i){\n        U l=i-1,r=n-1;\n        while(l<r){\n      \
    \      const U mid=l+(r-l+1)/2;\n            if(bounded_binomial_count(mid,i,rank))l=mid;\n\
    \            else r=mid-1;\n        }\n        rank-=*bounded_binomial_count(l,i,rank);\n\
    \        ans[i-1]=l;\n        n=l;\n    }\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CombinationIndex.hpp
  requiredBy:
  - tests/daily_polynomial_and_count_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CombinationIndex.hpp
layout: document
title: "\u56FA\u5B9A\u500B\u6570\u306E\u7D44\u5408\u305B\u306E\u9806\u4F4D\u3068\u9006\
  \u5F15\u304D"
---

$0,\dots,N-1$ から $K$ 個を重複なく選ぶ組合せに対して、同じ個数の組合せ内での順位と逆引きを求める。

## API

- `bounded_binomial_count(n,k,cap)`：$\binom nk$ が `cap` 以下ならその値、超過なら `nullopt`。
  $k>n$ では $0$、`cap` を省略した場合は `UINT64_MAX`。
- `colex_combination_rank(n,a)`：組合せ $a$ を昇順の配列で受け取る。最大の異なる要素が小さい方を先にする colex 順の $0$ 始まり順位を返します。
  重複、逆順、または範囲外の要素は `std::invalid_argument`。順位が `UINT64_MAX` を超えれば `nullopt`。ただしあふれを検出した後も、残りの要素の妥当性は検査します。
- `colex_combination_unrank(n,k,rank)`：指定順位の組合せを昇順で返します。範囲外の順位や $k>n$ は `nullopt`。
  全組合せ数が `UINT64_MAX` を超えても、指定順位が実在し表現できれば復元できます。空組合せの順位は $0$。有効な順位でも、出力配列の長さが型の上限を超える場合は `std::length_error`。

## 計算量

二項係数は $O(\min(K,N-K))$ 回以下の最大公約数で計算する。順位は $K$ 回の二項係数、逆引きは $O(K\log N)$ 回の二項係数を使う（$N\le1$ では定数回）。逆引きの出力領域は $O(K)$。

~~~cpp
#include "daily/algorithm/CombinationIndex.hpp"
#include <cassert>
int main() {
    const std::vector<std::uint64_t> a{1,3,5};
    const auto k=eez::daily::colex_combination_rank(7,a);
    assert(k && *k==14 && eez::daily::colex_combination_unrank(7,3,*k)==a);
}
~~~
