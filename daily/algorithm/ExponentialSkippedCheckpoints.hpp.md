---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExponentialSkippedCheckpoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExponentialSkippedCheckpoints.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ExponentialSkippedCheckpoints.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\
    \n#include <bit>\n#include <cmath>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline long double exponential_skipped_checkpoints(const std::vector<std::pair<std::int32_t,std::int32_t>>&p){\n\
    \    using namespace transport_detail;int n=size(p.size());if(n<2)return 0;U bound=0;\n\
    \    for(int i=1;i<n;++i){auto dx=std::int64_t(p[i].first)-p[i-1].first,dy=std::int64_t(p[i].second)-p[i-1].second;bound+=U(dx<0?-dx:dx)+U(dy<0?-dy:dy);}\n\
    \    int k=std::min(n-2,int(std::bit_width(bound)));auto width=std::size_t(k+1);\n\
    \    if(std::size_t(n)>std::vector<long double>().max_size()/width)throw std::length_error(\"\
    checkpoint states\");\n    constexpr auto hi=std::numeric_limits<long double>::infinity();std::vector<long\
    \ double>dp(std::size_t(n)*width,hi);dp[0]=0;\n    auto cell=[&](int i,int miss)->long\
    \ double&{return dp[std::size_t(i)*width+miss];};\n    for(int i=1;i<n;++i)for(int\
    \ jump=0;jump<=k&&jump<i;++jump){int j=i-jump-1;\n        long double dist=std::hypot(static_cast<long\
    \ double>(p[i].first)-p[j].first,static_cast<long double>(p[i].second)-p[j].second);\n\
    \        for(int miss=jump;miss<=k;++miss)cell(i,miss)=std::min(cell(i,miss),cell(j,miss-jump)+dist);}\n\
    \    auto ans=cell(n-1,0);for(int miss=1;miss<=k;++miss)ans=std::min(ans,cell(n-1,miss)+std::ldexp(1.0L,miss-1));return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExponentialSkippedCheckpoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExponentialSkippedCheckpoints.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <cmath>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline long double exponential_skipped_checkpoints(const\
    \ std::vector<std::pair<std::int32_t,std::int32_t>>&p){\n    using namespace transport_detail;int\
    \ n=size(p.size());if(n<2)return 0;U bound=0;\n    for(int i=1;i<n;++i){auto dx=std::int64_t(p[i].first)-p[i-1].first,dy=std::int64_t(p[i].second)-p[i-1].second;bound+=U(dx<0?-dx:dx)+U(dy<0?-dy:dy);}\n\
    \    int k=std::min(n-2,int(std::bit_width(bound)));auto width=std::size_t(k+1);\n\
    \    if(std::size_t(n)>std::vector<long double>().max_size()/width)throw std::length_error(\"\
    checkpoint states\");\n    constexpr auto hi=std::numeric_limits<long double>::infinity();std::vector<long\
    \ double>dp(std::size_t(n)*width,hi);dp[0]=0;\n    auto cell=[&](int i,int miss)->long\
    \ double&{return dp[std::size_t(i)*width+miss];};\n    for(int i=1;i<n;++i)for(int\
    \ jump=0;jump<=k&&jump<i;++jump){int j=i-jump-1;\n        long double dist=std::hypot(static_cast<long\
    \ double>(p[i].first)-p[j].first,static_cast<long double>(p[i].second)-p[j].second);\n\
    \        for(int miss=jump;miss<=k;++miss)cell(i,miss)=std::min(cell(i,miss),cell(j,miss-jump)+dist);}\n\
    \    auto ans=cell(n-1,0);for(int miss=1;miss<=k;++miss)ans=std::min(ans,cell(n-1,miss)+std::ldexp(1.0L,miss-1));return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExponentialSkippedCheckpoints.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExponentialSkippedCheckpoints.hpp
layout: document
title: "\u7D4C\u7531\u70B9\u306E\u7701\u7565\u6570\u306B\u6307\u6570\u8CBB\u7528\u3092\
  \u8AB2\u3059\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u7D4C\u8DEF\u6700\u5C0F\u5316"
---

## 問題

平面上の順序付き地点の一部を飛ばして両端を結び、ユークリッド距離と省略個数の指数罰金の合計を最小にする。

## API

`exponential_skipped_checkpoints(points)`。`int32_t` 座標を格納した `(x,y)` 列。0, 1 地点の答えは 0。結果は `long double`、距離は浮動小数点による近似。罰金は飛ばした数 $s>0$ に対し $2^{s-1}$、$s=0$ では 0。

## 計算量

全隣接地点間のマンハッタン距離和を $B$、$K=\min(N,1+\lfloor\log_2\max(1,B)\rfloor)$ として時間 $O(NK^2)$、空間 $O(NK)$。

## なぜ正しいか

全地点を通過する場合のユークリッド距離は $B$ 以下なので、罰金だけで $B$ を超える候補は不要。直前に通った地点とその間で飛ばす個数を選ぶと遷移が定まり、地点と累積省略数による DP を使える。罰金での枝刈りは整数の上界と比較するため、浮動小数点の切り捨てには依存しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExponentialSkippedCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=exponential_skipped_checkpoints({{0,0},{3,4},{6,0}});
    assert(x==7);
}
~~~
{% endraw %}
