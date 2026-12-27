---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedSubsetSpreadSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedSubsetSpreadSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedSubsetSpreadSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedSubsetSpreadSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t fixed_subset_spread_sum(std::span<const std::int32_t> values,std::size_t\
    \ k){\n    using U=std::uint64_t;constexpr U p=1000000007;const auto n=values.size();if(n>=p)throw\
    \ std::length_error(\"size below modulus required\");\n    if(k<=1||k>n)return\
    \ 0;\n    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<U>\
    \ inv(n+1);inv[1]=1;\n    for(std::size_t i=2;i<=n;++i)inv[i]=p-p/i*inv[p%i]%p;\n\
    \    U choose=1,sum=0;for(std::size_t i=k-1;i<n;++i){auto diff=std::int64_t(a[i])-a[n-1-i];U\
    \ v=U((diff%std::int64_t(p)+std::int64_t(p))%std::int64_t(p));sum=(sum+v*choose)%p;\n\
    \        if(i+1<n)choose=choose*(i+1)%p*inv[i+2-k]%p;}\n    return std::uint32_t(sum);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedSubsetSpreadSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedSubsetSpreadSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t fixed_subset_spread_sum(std::span<const std::int32_t> values,std::size_t\
    \ k){\n    using U=std::uint64_t;constexpr U p=1000000007;const auto n=values.size();if(n>=p)throw\
    \ std::length_error(\"size below modulus required\");\n    if(k<=1||k>n)return\
    \ 0;\n    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<U>\
    \ inv(n+1);inv[1]=1;\n    for(std::size_t i=2;i<=n;++i)inv[i]=p-p/i*inv[p%i]%p;\n\
    \    U choose=1,sum=0;for(std::size_t i=k-1;i<n;++i){auto diff=std::int64_t(a[i])-a[n-1-i];U\
    \ v=U((diff%std::int64_t(p)+std::int64_t(p))%std::int64_t(p));sum=(sum+v*choose)%p;\n\
    \        if(i+1<n)choose=choose*(i+1)%p*inv[i+2-k]%p;}\n    return std::uint32_t(sum);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedSubsetSpreadSum.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedSubsetSpreadSum.hpp
layout: document
title: "\u5168\u3066\u306E\u5B9A\u6570\u500B\u9078\u629E\u306B\u3064\u3044\u3066\u6700\
  \u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u3092\u8DB3\u3059"
---

符号付き整数の袋からちょうど $K$ 個を選ぶ。等しい値でも元の添字が異なれば別の選択とする。 全選択の最大値と最小値の差の総和を法 $10^9+7$ で求める。

## API

`fixed_subset_spread_sum(a,k)`。空選択・$K>N$ の結果は0。要素数は法未満。負数・重複可。

~~~cpp
#include "daily/algorithm/FixedSubsetSpreadSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-3,1,4}; assert(fixed_subset_spread_sum(a,2)==14);
}
~~~

## 正当性と計算量

添字で同値を区別した整列順を固定する。整列後の $i$ 番目が最後に選ばれる組数は $\binom{i}{K-1}$、最初に選ばれる組数は $\binom{N-1-i}{K-1}$。その差を値に掛けて累積する。隣り合う二項係数を更新する逆数は一次漸化式で前計算する。

時間 $O(N\log N)$、空間 $O(N)$。
