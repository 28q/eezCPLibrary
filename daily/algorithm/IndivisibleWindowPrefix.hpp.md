---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleWindowPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleWindowPrefix.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndivisibleWindowPrefix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleWindowPrefix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IndivisibleWindowGrant{std::size_t left,right;int\
    \ amount;};\n// Each grant offers its WHOLE amount independently to any subset\
    \ of positions\n// in its interval. Return first prefix length that can realize\
    \ every target.\ninline std::optional<std::size_t> indivisible_window_prefix(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const IndivisibleWindowGrant>\
    \ grants,\n        std::size_t word_budget=2'000'000){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    for(auto [l,r,a]:grants)if(l>r || r>n || a<0)return std::nullopt;\n\
    \    std::vector<std::vector<std::uint64_t>> dp(n);std::vector<std::size_t> need(n);std::size_t\
    \ pending=0;\n    for(std::size_t i=0;i<n;++i){\n        auto d=std::int64_t(q[i])-p[i];if(d<0)return\
    \ std::nullopt;\n        need[i]=std::size_t(d);\n        if(d){const auto b=need[i]/64+1;if(b>word_budget)throw\
    \ std::length_error(\"subset rows exceed word budget\");\n            word_budget-=b;dp[i].assign(b,0);dp[i][0]=1;++pending;}\n\
    \    }\n    if(!pending)return 0;\n    for(std::size_t t=0;t<grants.size();++t){\n\
    \        auto [l,r,amount]=grants[t];const std::size_t a=std::size_t(amount);if(!a)continue;\n\
    \        for(std::size_t i=l;i<r;++i){\n            auto &v=dp[i];if(v.empty()\
    \ || a>need[i])continue;\n            const auto shift=a/64,bit=a%64;\n      \
    \      for(std::size_t j=v.size();j-->shift;){\n                auto word=v[j-shift]<<bit;\n\
    \                if(bit && j>shift)word|=v[j-shift-1]>>(64-bit);\n           \
    \     v[j]|=word;\n            }\n            if((v[need[i]/64]>>(need[i]%64))&1){v.clear();--pending;}\n\
    \        }\n        if(!pending)return t+1;\n    }\n    return std::nullopt;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleWindowPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleWindowPrefix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IndivisibleWindowGrant{std::size_t left,right;int\
    \ amount;};\n// Each grant offers its WHOLE amount independently to any subset\
    \ of positions\n// in its interval. Return first prefix length that can realize\
    \ every target.\ninline std::optional<std::size_t> indivisible_window_prefix(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const IndivisibleWindowGrant>\
    \ grants,\n        std::size_t word_budget=2'000'000){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    for(auto [l,r,a]:grants)if(l>r || r>n || a<0)return std::nullopt;\n\
    \    std::vector<std::vector<std::uint64_t>> dp(n);std::vector<std::size_t> need(n);std::size_t\
    \ pending=0;\n    for(std::size_t i=0;i<n;++i){\n        auto d=std::int64_t(q[i])-p[i];if(d<0)return\
    \ std::nullopt;\n        need[i]=std::size_t(d);\n        if(d){const auto b=need[i]/64+1;if(b>word_budget)throw\
    \ std::length_error(\"subset rows exceed word budget\");\n            word_budget-=b;dp[i].assign(b,0);dp[i][0]=1;++pending;}\n\
    \    }\n    if(!pending)return 0;\n    for(std::size_t t=0;t<grants.size();++t){\n\
    \        auto [l,r,amount]=grants[t];const std::size_t a=std::size_t(amount);if(!a)continue;\n\
    \        for(std::size_t i=l;i<r;++i){\n            auto &v=dp[i];if(v.empty()\
    \ || a>need[i])continue;\n            const auto shift=a/64,bit=a%64;\n      \
    \      for(std::size_t j=v.size();j-->shift;){\n                auto word=v[j-shift]<<bit;\n\
    \                if(bit && j>shift)word|=v[j-shift-1]>>(64-bit);\n           \
    \     v[j]|=word;\n            }\n            if((v[need[i]/64]>>(need[i]%64))&1){v.clear();--pending;}\n\
    \        }\n        if(!pending)return t+1;\n    }\n    return std::nullopt;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndivisibleWindowPrefix.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndivisibleWindowPrefix.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u5404\u70B9\u3078\u306E\u4E0D\u53EF\u5206\
  \u306A\u52A0\u7B97\u3092\u9078\u3076\u76EE\u6A19\u5217\u306E\u521D\u5230\u9054\u6642\
  \u523B"
---

値列と時系列の指定区間・加算量の組が与えられる。各更新で区間内の各位置について指定量を加えるか何もしないかを選ぶ。目標列に厳密一致できる最短の更新接頭辞長を求める。 全位置で厳密一致できる最短の先頭クエリ数。

## API

`eez::daily::indivisible_window_prefix(p,q,grants,word_budget)`

各操作の量は非負。中間量だけの付与は不可。初回から一致なら 0。長さ違い・不正・不能は `std::nullopt`。bitset の 64 ビット語数合計が指定予算（既定 2,000,000）を超えた場合は `std::length_error`。

**計算量：** 最大不足量 $D$、処理窓の延べ長 $W$、付与数 $M$ として $O(N+M+(N+W)(1+D/64))$ 時間。空間は各不足量分のビット列と $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IndivisibleWindowPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0},q{5};
    std::vector<IndivisibleWindowGrant> g{ {0,1,2},{0,1,4},{0,1,3} };
    assert(indivisible_window_prefix(p,q,g)==3);
}
~~~

## 成立する理由

同じ窓を使っても各位置の選択は独立なので、位置ごとに 0/1 部分和の集合を持つ。量 $a$ が届くとビット集合 $S$ を $S\cup(S+a)$ に更新する。語を上位から走査して同一クエリの複数回利用を防ぐ。各位置が目標を最初に作れるようになった後は続きの配布を無視できる。全部が初めて成功した時刻が答え。
