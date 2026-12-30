---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RestStopLeadRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestStopLeadRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/RestStopLeadRewards.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RestStopLeadRewards.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RestStopLeadRewards.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct RestLeadPlan{std::uint64_t\
    \ reward=0;std::vector<std::pair<int,std::uint64_t>> rests;};\ninline RestLeadPlan\
    \ rest_stop_lead_rewards(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ stops,\n                                          std::uint32_t lead_per_unit){\n\
    \    using namespace transport_detail;int n=size(stops.size());\n    for(int i=1;i<n;++i)check(stops[i-1].first<stops[i].first);\n\
    \    std::vector<int> selected;std::uint32_t high=0;\n    for(int i=n;i-->0;)if(stops[i].second>high){high=stops[i].second;selected.push_back(i);}\n\
    \    RestLeadPlan p;std::uint32_t prev=0;\n    for(auto it=selected.rbegin();it!=selected.rend();++it){\n\
    \        auto [x,price]=stops[*it];auto time=U(x-prev)*lead_per_unit;\n      \
    \  if(time>std::numeric_limits<U>::max()/price)throw std::overflow_error(\"rest\
    \ stop reward\");\n        p.reward=add(p.reward,time*price);\n        if(time)p.rests.emplace_back(*it,time);\n\
    \        prev=x;\n    }\n    return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestStopLeadRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestStopLeadRewards.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RestLeadPlan{std::uint64_t reward=0;std::vector<std::pair<int,std::uint64_t>>\
    \ rests;};\ninline RestLeadPlan rest_stop_lead_rewards(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ stops,\n                                          std::uint32_t lead_per_unit){\n\
    \    using namespace transport_detail;int n=size(stops.size());\n    for(int i=1;i<n;++i)check(stops[i-1].first<stops[i].first);\n\
    \    std::vector<int> selected;std::uint32_t high=0;\n    for(int i=n;i-->0;)if(stops[i].second>high){high=stops[i].second;selected.push_back(i);}\n\
    \    RestLeadPlan p;std::uint32_t prev=0;\n    for(auto it=selected.rbegin();it!=selected.rend();++it){\n\
    \        auto [x,price]=stops[*it];auto time=U(x-prev)*lead_per_unit;\n      \
    \  if(time>std::numeric_limits<U>::max()/price)throw std::overflow_error(\"rest\
    \ stop reward\");\n        p.reward=add(p.reward,time*price);\n        if(time)p.rests.emplace_back(*it,time);\n\
    \        prev=x;\n    }\n    return p;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RestStopLeadRewards.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RestStopLeadRewards.hpp
layout: document
title: "\u4E00\u6B21\u5143\u4F4D\u7F6E\u3054\u3068\u306E\u7D2F\u7A4D\u6642\u9593\u4E88\
  \u7B97\u4ED8\u304D\u7DDA\u5F62\u5229\u5F97\u914D\u5206\u6700\u5927\u5316"
---

## 問題

数直線を先行する人は1単位進むごとに一定の時間差を稼ぎ、休憩所でその時間を消費して単位時間あたりの報酬を得る。後続者より遅れない休憩列で最大報酬を求める。

## API

`rest_stop_lead_rewards(stops,lead_per_unit)` は `{reward, rests}`。原点からの位置と単価はいずれも非負32ビット、位置は狭義増加。`rests` の各組は `(休憩所ID, 時間)`。64ビットの最大報酬を超える場合は `overflow_error`。

## 計算量

$N$ 箇所について $O(N)$ 時間、$O(N)$ 領域。

## なぜ正しいか

その先により高単価の休憩所がある地点で時間を使うより、後まで持ち越した方が良い。右から見た最大単価の更新点だけを採用し、時刻順に、前の採用地点からのリードをそこで全て使えば各区間の時間を可能な最高単価に割り当てられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestStopLeadRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>> s{{2,3},{4,5},{5,1}};
    auto p=rest_stop_lead_rewards(s,2);assert(p.reward==42);
}
~~~
{% endraw %}
