---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DegradingTireRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegradingTireRace.hpp
  bundledCode: "#line 2 \"daily/algorithm/DegradingTireRace.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DegradingTireRace.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DegradingTireRace.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::int64_t degrading_tire_race(std::span<const\
    \ std::pair<int,int>> tires,int change,int laps) {\n    using I=std::int64_t;\n\
    \    transport_detail::check(change>=0&&laps>=0&&!tires.empty());\n    int fresh=std::numeric_limits<int>::max();\n\
    \    for(auto [f,r]:tires){transport_detail::check(f>0&&r>=2);fresh=std::min(fresh,f);}\n\
    \    const I limit=I(change)+fresh, inf=std::numeric_limits<I>::max();\n    std::vector<I>\
    \ stint(1,0);\n    for(auto [f,r]:tires){\n        I lap=f,total=0;\n        for(int\
    \ len=1;len<=laps&&lap<=limit;++len){\n            total+=lap;\n            if(static_cast<int>(stint.size())==len)\
    \ stint.push_back(total);\n            else stint[len]=std::min(stint[len],total);\n\
    \            if(lap>limit/r)break;\n            lap*=r;\n        }\n    }\n  \
    \  std::vector<I> dp(static_cast<std::size_t>(laps)+1,inf);dp[0]=0;\n    for(std::size_t\
    \ n=1;n<dp.size();++n)for(std::size_t j=1;j<stint.size()&&j<=n;++j) {\n      \
    \  const I y=stint[j]+(n==j?0:change);\n        if(y<=inf-dp[n-j])dp[n]=std::min(dp[n],dp[n-j]+y);\n\
    \    }\n    return dp.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegradingTireRace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DegradingTireRace.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t degrading_tire_race(std::span<const std::pair<int,int>>\
    \ tires,int change,int laps) {\n    using I=std::int64_t;\n    transport_detail::check(change>=0&&laps>=0&&!tires.empty());\n\
    \    int fresh=std::numeric_limits<int>::max();\n    for(auto [f,r]:tires){transport_detail::check(f>0&&r>=2);fresh=std::min(fresh,f);}\n\
    \    const I limit=I(change)+fresh, inf=std::numeric_limits<I>::max();\n    std::vector<I>\
    \ stint(1,0);\n    for(auto [f,r]:tires){\n        I lap=f,total=0;\n        for(int\
    \ len=1;len<=laps&&lap<=limit;++len){\n            total+=lap;\n            if(static_cast<int>(stint.size())==len)\
    \ stint.push_back(total);\n            else stint[len]=std::min(stint[len],total);\n\
    \            if(lap>limit/r)break;\n            lap*=r;\n        }\n    }\n  \
    \  std::vector<I> dp(static_cast<std::size_t>(laps)+1,inf);dp[0]=0;\n    for(std::size_t\
    \ n=1;n<dp.size();++n)for(std::size_t j=1;j<stint.size()&&j<=n;++j) {\n      \
    \  const I y=stint[j]+(n==j?0:change);\n        if(y<=inf-dp[n-j])dp[n]=std::min(dp[n],dp[n-j]+y);\n\
    \    }\n    return dp.back();\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DegradingTireRace.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DegradingTireRace.hpp
layout: document
title: "\u9023\u7D9A\u51E6\u7406\u6642\u9593\u304C\u7B49\u6BD4\u5897\u52A0\u3057\u56FA\
  \u5B9A\u8CBB\u7528\u3067\u30EA\u30BB\u30C3\u30C8\u3067\u304D\u308B\u6700\u77ED\u51E6\
  \u7406\u6642\u9593"
---

## 問題

新品での周回時間 $f$ と連続周回ごとの倍率 $r$ が異なるタイヤを何本でも使える。交換時間が一定のとき、規定の周回数を走り切る最短時間を求める。

## API

`degrading_tire_race(tires,change,laps)` は最短時間を符号付き64ビットで返す。各タイヤは `(first,ratio)` でどちらも符号付き32ビット、`first>=1`、`ratio>=2`。タイヤは1種類以上、`change` と `laps` は非負。最初の装着に交換時間はかからない。

## 計算量

許す最長スティントを $L$、種類数を $T$、周回数を $N$ とし、$O((T+N)L)$ 時間、$O(N+L)$ 領域。$L=O(\log(2+C+F))$（$C$ は交換時間、$F$ は最小初周時間）。

## なぜ正しいか

次の1周が「交換して最速の新品で1周」より遅ければ、そのタイヤを使い続ける必要はない。連続何周まで有利かを種類別に列挙し、長さごとの最小連続時間を求める。最終スティントの長さを全て試す DP が、すべての有用な交換列を網羅する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DegradingTireRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> tires{{2,3},{3,4}};
    assert(degrading_tire_race(tires,5,4)==21);
}
~~~
{% endraw %}
