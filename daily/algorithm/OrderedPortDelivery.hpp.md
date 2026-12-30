---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPortDelivery.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPortDelivery.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedPortDelivery.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPortDelivery.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedPortDelivery.hpp\"\
    \n#include <optional>\n#include <deque>\n#include <utility>\nnamespace eez::daily\
    \ {\nstruct PortDeliveryPlan {std::int64_t legs;std::vector<int> ends;};\n// Load\
    \ boxes in input order; a trip visits their ports in that order then returns to\
    \ storage.\ninline std::optional<PortDeliveryPlan> ordered_port_delivery(std::span<const\
    \ int> ports,\n        std::span<const std::uint64_t> weights,int max_boxes,std::uint64_t\
    \ max_weight) {\n    using namespace transport_detail;using I=std::int64_t;\n\
    \    const int n=size(ports.size());check(weights.size()==ports.size() && max_boxes>=0);\n\
    \    std::vector<I> dp(std::size_t(n)+1);std::vector<int> par(dp.size());std::deque<std::pair<int,I>>\
    \ dq;\n    int left=0;I changes=0;U load=0;\n    for(int j=0;j<n;++j){U w=weights[j];if(w>max_weight\
    \ || !max_boxes)return std::nullopt;\n        while(left<j && (j-left>=max_boxes\
    \ || load>max_weight-w)){load-=weights[left++];}\n        load+=w;changes+=j>0\
    \ && ports[j-1]!=ports[j];\n        I val=dp[j]-changes;\n        while(!dq.empty()\
    \ && dq.back().second>=val)dq.pop_back();\n        dq.emplace_back(j,val);\n \
    \       while(dq.front().first<left)dq.pop_front();\n        dp[j+1]=dq.front().second+changes+2;par[j+1]=dq.front().first;\n\
    \    }\n    PortDeliveryPlan ans{dp[n],{}};for(int i=n;i;i=par[i])ans.ends.push_back(i);std::reverse(ans.ends.begin(),ans.ends.end());return\
    \ ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPortDelivery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPortDelivery.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <deque>\n\
    #include <utility>\nnamespace eez::daily {\nstruct PortDeliveryPlan {std::int64_t\
    \ legs;std::vector<int> ends;};\n// Load boxes in input order; a trip visits their\
    \ ports in that order then returns to storage.\ninline std::optional<PortDeliveryPlan>\
    \ ordered_port_delivery(std::span<const int> ports,\n        std::span<const std::uint64_t>\
    \ weights,int max_boxes,std::uint64_t max_weight) {\n    using namespace transport_detail;using\
    \ I=std::int64_t;\n    const int n=size(ports.size());check(weights.size()==ports.size()\
    \ && max_boxes>=0);\n    std::vector<I> dp(std::size_t(n)+1);std::vector<int>\
    \ par(dp.size());std::deque<std::pair<int,I>> dq;\n    int left=0;I changes=0;U\
    \ load=0;\n    for(int j=0;j<n;++j){U w=weights[j];if(w>max_weight || !max_boxes)return\
    \ std::nullopt;\n        while(left<j && (j-left>=max_boxes || load>max_weight-w)){load-=weights[left++];}\n\
    \        load+=w;changes+=j>0 && ports[j-1]!=ports[j];\n        I val=dp[j]-changes;\n\
    \        while(!dq.empty() && dq.back().second>=val)dq.pop_back();\n        dq.emplace_back(j,val);\n\
    \        while(dq.front().first<left)dq.pop_front();\n        dp[j+1]=dq.front().second+changes+2;par[j+1]=dq.front().first;\n\
    \    }\n    PortDeliveryPlan ans{dp[n],{}};for(int i=n;i;i=par[i])ans.ends.push_back(i);std::reverse(ans.ends.begin(),ans.ends.end());return\
    \ ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedPortDelivery.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPortDelivery.hpp
layout: document
title: "\u9806\u5E8F\u56FA\u5B9A\u8981\u7D20\u306E\u5BB9\u91CF\u30FB\u8DDD\u96E2\u5236\
  \u7D04\u4ED8\u304D\u6700\u5C0F\u79FB\u52D5\u8CBB\u7528"
---

## 問題

箱の行き先と重さが順に与えられる。個数・総重量の上限を守って連続する箱を積み、順に配送して倉庫へ戻るとき、移動区間数の最小値を求める。

## API

`ordered_port_delivery(ports,weights,max_boxes,max_weight)` は最少移動区間数・各便の箱の範囲を返す。

同じ港で連続して降ろす箱には移動を課さない。どの港間の移動も1、倉庫の出発と帰還も各1。ports の番号は任意で倉庫とは別。1箱も運べない場合は nullopt（空入力は0）。

## 計算量

$N$ は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

1便の費用は 2 と、便内で隣り合う港が変わる回数の和。港変更数の累積和で区間費用を分離すると、DPは実行可能な左端の区間最小値を取るだけになる。左端は重量と個数の2条件で右へしか動かず、単調キューで全遷移を線形に処理する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedPortDelivery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> port{2,2,3}; std::vector<std::uint64_t> w{2,1,2};
    auto s=ordered_port_delivery(port,w,3,5);assert(s && s->legs==3);
}
~~~
{% endraw %}
