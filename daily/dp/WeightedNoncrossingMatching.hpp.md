---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  - icon: ':warning:'
    path: verify/custom/atcoder-typical90-019.cpp
    title: verify/custom/atcoder-typical90-019.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/WeightedNoncrossingMatching.hpp
  bundledCode: "#line 2 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T>\nstruct WeightedNoncrossingMatching {\n    T cost;\n  \
    \  std::vector<std::pair<std::size_t,std::size_t>> pairs;\n};\n\n// Weight returns\
    \ std::optional<T> for each pair i<j; nullopt forbids that pair.\ntemplate<class\
    \ T,class Weight,class Better=std::less<T>>\nstd::optional<WeightedNoncrossingMatching<T>>\
    \ weighted_noncrossing_matching(\n    std::size_t n,Weight weight,bool perfect,const\
    \ T& zero=T{0},Better better={}) {\n    using I=std::size_t;\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"matching interval too long\");\n    if(perfect &&\
    \ n%2) return std::nullopt;\n    std::vector<std::vector<std::optional<T>>> cost(n,std::vector<std::optional<T>>(n));\n\
    \    for(I i=0;i<n;++i) for(I j=i+1;j<n;++j) cost[i][j]=weight(i,j);\n    std::vector<std::vector<std::optional<T>>>\
    \ dp(n+1,std::vector<std::optional<T>>(n+1));\n    std::vector<std::vector<I>>\
    \ pick(n+1,std::vector<I>(n+1,n));\n    for(I i=0;i<=n;++i) dp[i][i]=zero;\n \
    \   for(I len=1;len<=n;++len) {\n        if(perfect && len%2) continue;\n    \
    \    for(I l=0;l<=n-len;++l) {\n            const auto r=l+len;\n            if(!perfect)\
    \ dp[l][r]=dp[l+1][r];\n            for(auto j=l+1;j<r;j+=perfect?2:1) {\n   \
    \             if(!cost[l][j] || !dp[l+1][j] || !dp[j+1][r]) continue;\n      \
    \          const auto value=*cost[l][j]+*dp[l+1][j]+*dp[j+1][r];\n           \
    \     if(!dp[l][r] || better(value,*dp[l][r])) {\n                    dp[l][r]=value;pick[l][r]=j;\n\
    \                }\n            }\n        }\n    }\n    if(!dp[0][n]) return\
    \ std::nullopt;\n    WeightedNoncrossingMatching<T> out{*dp[0][n],{}};\n    std::vector<std::pair<I,I>>\
    \ pending{{0,n}};\n    while(!pending.empty()) {\n        const auto [l,r]=pending.back();\n\
    \        pending.pop_back();\n        if(l==r) continue;\n        const auto j=pick[l][r];\n\
    \        if(j==n) pending.push_back({l+1,r});\n        else {\n            out.pairs.push_back({l,j});\n\
    \            pending.push_back({j+1,r});\n            pending.push_back({l+1,j});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/WeightedNoncrossingMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T>\nstruct WeightedNoncrossingMatching {\n    T cost;\n  \
    \  std::vector<std::pair<std::size_t,std::size_t>> pairs;\n};\n\n// Weight returns\
    \ std::optional<T> for each pair i<j; nullopt forbids that pair.\ntemplate<class\
    \ T,class Weight,class Better=std::less<T>>\nstd::optional<WeightedNoncrossingMatching<T>>\
    \ weighted_noncrossing_matching(\n    std::size_t n,Weight weight,bool perfect,const\
    \ T& zero=T{0},Better better={}) {\n    using I=std::size_t;\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"matching interval too long\");\n    if(perfect &&\
    \ n%2) return std::nullopt;\n    std::vector<std::vector<std::optional<T>>> cost(n,std::vector<std::optional<T>>(n));\n\
    \    for(I i=0;i<n;++i) for(I j=i+1;j<n;++j) cost[i][j]=weight(i,j);\n    std::vector<std::vector<std::optional<T>>>\
    \ dp(n+1,std::vector<std::optional<T>>(n+1));\n    std::vector<std::vector<I>>\
    \ pick(n+1,std::vector<I>(n+1,n));\n    for(I i=0;i<=n;++i) dp[i][i]=zero;\n \
    \   for(I len=1;len<=n;++len) {\n        if(perfect && len%2) continue;\n    \
    \    for(I l=0;l<=n-len;++l) {\n            const auto r=l+len;\n            if(!perfect)\
    \ dp[l][r]=dp[l+1][r];\n            for(auto j=l+1;j<r;j+=perfect?2:1) {\n   \
    \             if(!cost[l][j] || !dp[l+1][j] || !dp[j+1][r]) continue;\n      \
    \          const auto value=*cost[l][j]+*dp[l+1][j]+*dp[j+1][r];\n           \
    \     if(!dp[l][r] || better(value,*dp[l][r])) {\n                    dp[l][r]=value;pick[l][r]=j;\n\
    \                }\n            }\n        }\n    }\n    if(!dp[0][n]) return\
    \ std::nullopt;\n    WeightedNoncrossingMatching<T> out{*dp[0][n],{}};\n    std::vector<std::pair<I,I>>\
    \ pending{{0,n}};\n    while(!pending.empty()) {\n        const auto [l,r]=pending.back();\n\
    \        pending.pop_back();\n        if(l==r) continue;\n        const auto j=pick[l][r];\n\
    \        if(j==n) pending.push_back({l+1,r});\n        else {\n            out.pairs.push_back({l,j});\n\
    \            pending.push_back({j+1,r});\n            pending.push_back({l+1,j});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/WeightedNoncrossingMatching.hpp
  requiredBy:
  - tests/daily_interval_counts_and_lattice.cpp
  - verify/custom/atcoder-typical90-019.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/WeightedNoncrossingMatching.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u975E\u4EA4\u5DEE\u30DE\u30C3\u30C1\u30F3\u30B0"
---

## 問題

順序付きの点列と、許可された組の重みが与えられる。各点を高々1回使い、弧が交差しないマッチングの重み和を最適化する。交差は $$i<k<j<l$$ を満たす2組 $$(i,j),(k,l)$$ のことで、弧の入れ子は許す。

## API

`weighted_noncrossing_matching<T>(n,weight,perfect[,zero,better])`

`weight(i,j)` は0始まりの $$i<j$$ に `std::optional<T>` を返す。空なら組を禁止する。完全マッチングで点数が奇数の場合を除き、全ての候補組を一度ずつ照会する。
`perfect=true` はすべての点を使用する。偽なら未使用点を許す。解がないときは `std::nullopt`。あれば `cost` と、左端添字の昇順の組 `pairs` を返す。完全マッチングの点数0は費用 `zero` の空解。未使用を許す場合は、どの点も使わない空解も候補。
既定は最小化。`zero` は加法単位元。最大化には `std::greater<T>` を渡せる。比較は同じ値の加算で順序を保つものを使い、中間値が表せる型を選ぶ。

[競プロ典型90問 019: Pick Two](https://atcoder.jp/contests/typical90/tasks/typical90_s) は完全マッチングの具体例。

## 計算量

時間 $$O(n^3)$$、領域 $$O(n^2)$$。別途、$$n(n-1)/2$$ 回の重み取得。奇数点の完全マッチングは重みを取得せず定数時間。

## 使用例

~~~cpp
#include "daily/dp/WeightedNoncrossingMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto p=eez::daily::weighted_noncrossing_matching<long long>(4,[](auto i,auto j) {
        return std::optional<long long>((i+j==3)?0:5);
    },true).value();
    assert(p.cost==0 && p.pairs.size()==2);
}
~~~
