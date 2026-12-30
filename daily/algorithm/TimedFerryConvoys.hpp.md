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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimedFerryConvoys.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedFerryConvoys.hpp
  bundledCode: "#line 2 \"daily/algorithm/TimedFerryConvoys.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedFerryConvoys.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TimedFerryConvoys.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\nstruct TimedFerryPlan {std::uint64_t\
    \ finish=0;struct Trip {int end;std::uint64_t depart;};std::vector<Trip> trips;};\n\
    // All cars start at one bank; empty return; minimize last arrival then number\
    \ of trips.\ninline std::optional<TimedFerryPlan> timed_ferry_convoys(std::span<const\
    \ std::uint64_t> arrivals,\n        int capacity,std::uint64_t crossing){\n  \
    \  using namespace transport_detail;const int n=size(arrivals.size());check(capacity>=0);\n\
    \    check(std::is_sorted(arrivals.begin(),arrivals.end()));TimedFerryPlan ans;if(n==0)return\
    \ ans;if(!capacity)return std::nullopt;\n    int end=1+(n-1)%capacity;U ready=0;\n\
    \    for(;;){U depart=std::max(ready,arrivals[end-1]);ans.trips.push_back({end,depart});\n\
    \        ans.finish=add(depart,crossing);if(end==n)break;\n        ready=add(ans.finish,crossing);end+=capacity;\n\
    \    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedFerryConvoys.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimedFerryConvoys.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\nstruct TimedFerryPlan {std::uint64_t finish=0;struct Trip {int end;std::uint64_t\
    \ depart;};std::vector<Trip> trips;};\n// All cars start at one bank; empty return;\
    \ minimize last arrival then number of trips.\ninline std::optional<TimedFerryPlan>\
    \ timed_ferry_convoys(std::span<const std::uint64_t> arrivals,\n        int capacity,std::uint64_t\
    \ crossing){\n    using namespace transport_detail;const int n=size(arrivals.size());check(capacity>=0);\n\
    \    check(std::is_sorted(arrivals.begin(),arrivals.end()));TimedFerryPlan ans;if(n==0)return\
    \ ans;if(!capacity)return std::nullopt;\n    int end=1+(n-1)%capacity;U ready=0;\n\
    \    for(;;){U depart=std::max(ready,arrivals[end-1]);ans.trips.push_back({end,depart});\n\
    \        ans.finish=add(depart,crossing);if(end==n)break;\n        ready=add(ans.finish,crossing);end+=capacity;\n\
    \    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TimedFerryConvoys.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimedFerryConvoys.hpp
layout: document
title: "\u5230\u7740\u6642\u523B\u4ED8\u304DFIFO\u5217\u306E\u5BB9\u91CF\u5236\u9650\
  \u4ED8\u304D\u5F80\u5FA9\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0"
---

## 問題

出発岸に到着順に現れる車と、フェリーの定員・片道時間が与えられる。最終到着を最も早くし、その中で最少の便数で全車を対岸へ運ぶ。

## API

`timed_ferry_convoys(arrivals,capacity,crossing)` は最終到着時刻・各便の乗車範囲と出航時刻を返す。

到着は uint64_t の非減少列。フェリーは時刻0に出発岸から使用可能で、空船で戻る。各 trip は排他的な車列終端と出航時刻。定員0で車があれば nullopt。時刻が uint64_t を超えれば overflow_error。

## 計算量

$N$ は車両数、$K$ は便数。 時間 $O(N)$、領域 $O(K)$。

## なぜ正しいか

最後の便から順に空席へ前の便の末尾を移しても、後ろの便の最後の乗員は変わらず、前の便が遅くなることはない。従って先頭だけが端数、以降は満席という最少便数の区切りが最終時刻についても最適。各便は乗員が揃い空船が戻った最初の時刻に出す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimedFerryConvoys.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{0,3,4};
    auto s=timed_ferry_convoys(a,2,2);assert(s && s->finish==6 && s->trips.size()==2);
}
~~~
{% endraw %}
