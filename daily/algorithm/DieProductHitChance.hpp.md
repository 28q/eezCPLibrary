---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DieProductHitChance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DieProductHitChance.hpp
  bundledCode: "#line 2 \"daily/algorithm/DieProductHitChance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DieProductHitChance.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t die_product_hit_chance(std::uint64_t n){\n    if(!n)throw\
    \ std::invalid_argument(\"positive target\");\n    constexpr std::uint64_t mod=998244353,inv5=598946612;\n\
    \    std::map<std::uint64_t,std::uint32_t> memo;auto solve=[&](auto&& self,std::uint64_t\
    \ t)->std::uint32_t{\n        if(t==1)return 1;\n        auto it=memo.find(t);if(it!=memo.end())return\
    \ it->second;std::uint64_t s=0;\n        for(unsigned d=2;d<=6;++d)if(t%d==0)s+=self(self,t/d);\n\
    \        return memo[t]=std::uint32_t((s%mod)*inv5%mod);};return solve(solve,n);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DieProductHitChance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DieProductHitChance.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t die_product_hit_chance(std::uint64_t n){\n    if(!n)throw\
    \ std::invalid_argument(\"positive target\");\n    constexpr std::uint64_t mod=998244353,inv5=598946612;\n\
    \    std::map<std::uint64_t,std::uint32_t> memo;auto solve=[&](auto&& self,std::uint64_t\
    \ t)->std::uint32_t{\n        if(t==1)return 1;\n        auto it=memo.find(t);if(it!=memo.end())return\
    \ it->second;std::uint64_t s=0;\n        for(unsigned d=2;d<=6;++d)if(t%d==0)s+=self(self,t/d);\n\
    \        return memo[t]=std::uint32_t((s%mod)*inv5%mod);};return solve(solve,n);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DieProductHitChance.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DieProductHitChance.hpp
layout: document
title: "\u51FA\u76EE\u3092\u9806\u306B\u639B\u3051\u3066\u521D\u3081\u3066\u76EE\u6A19\
  \u4EE5\u4E0A\u306B\u306A\u3063\u305F\u5024\u304C\u76EE\u6A19\u81EA\u8EAB\u3067\u3042\
  \u308B\u78BA\u7387\u3092\u6C42\u3081\u308B"
---

積を1から始め、目標 $n$ 以上になるまで一様六面ダイスの出目を掛ける。 停止時の積がちょうど $n$ である確率を法998244353で返す。

## API

`die_product_hit_chance(n)` は正64ビット目標を受ける。$n=1$ では既に到達しているので1。

~~~cpp
#include "daily/algorithm/DieProductHitChance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(die_product_hit_chance(2)==598946612 && die_product_hit_chance(7)==0);
}
~~~

## 正当性と計算量

残りの倍率が $t$ のとき、次の有効な出目は2から6で一様（1はやり直し）。$t$ がその出目で割り切れない枝からは到達しない。よって割り切れる $d$ に対する $F(t/d)$ を足して5で割り、$F(1)=1$ とすればよい。

異なる残倍率の数 $S$ に対し時間 $O(S\log(S+2))$、空間 $O(S+\log(n+2))$。
