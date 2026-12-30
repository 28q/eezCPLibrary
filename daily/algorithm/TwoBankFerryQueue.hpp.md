---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBankFerryQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBankFerryQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoBankFerryQueue.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBankFerryQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBankFerryQueue.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TwoBankFerryQueue.hpp\"\
    \n#include <utility>\nnamespace eez::daily {\n// Cars given in input order; stable\
    \ FIFO on each bank, ties keep original order.\ninline std::vector<std::uint64_t>\n\
    two_bank_ferry_queue(std::span<const std::pair<std::uint64_t, int>> arrival, int\
    \ capacity,\n                     std::uint64_t crossing) {\n    using namespace\
    \ transport_detail;\n    check(capacity > 0 && crossing > 0);\n    int n = size(arrival.size());\n\
    \    std::vector<int> queue[2];\n    for (int i = 0; i < n; ++i) {\n        auto\
    \ [t, b] = arrival[i];\n        (void)t;\n        check(b == 0 || b == 1);\n \
    \       queue[b].push_back(i);\n    }\n    for (auto &q : queue)\n        std::stable_sort(q.begin(),\
    \ q.end(),\n                         [&](int l, int r) { return arrival[l].first\
    \ < arrival[r].first; });\n    std::vector<U> finish(n);\n    int at[] = {0, 0};\n\
    \    int side = 0;\n    U tm = 0;\n    while (std::size_t(at[0]) < queue[0].size()\
    \ || std::size_t(at[1]) < queue[1].size()) {\n        U next = ~U(0);\n      \
    \  for (int b : {0, 1})\n            if (std::size_t(at[b]) < queue[b].size())\n\
    \                next = std::min(next, arrival[queue[b][at[b]]].first);\n    \
    \    tm = std::max(tm, next);\n        U end = add(tm, crossing);\n        for\
    \ (int k = 0; k < capacity && std::size_t(at[side]) < queue[side].size() &&\n\
    \                        arrival[queue[side][at[side]]].first <= tm;\n       \
    \      ++k)\n            finish[queue[side][at[side]++]] = end;\n        side\
    \ ^= 1;\n        tm = end;\n    }\n    return finish;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBankFerryQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBankFerryQueue.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily\
    \ {\n// Cars given in input order; stable FIFO on each bank, ties keep original\
    \ order.\ninline std::vector<std::uint64_t>\ntwo_bank_ferry_queue(std::span<const\
    \ std::pair<std::uint64_t, int>> arrival, int capacity,\n                    \
    \ std::uint64_t crossing) {\n    using namespace transport_detail;\n    check(capacity\
    \ > 0 && crossing > 0);\n    int n = size(arrival.size());\n    std::vector<int>\
    \ queue[2];\n    for (int i = 0; i < n; ++i) {\n        auto [t, b] = arrival[i];\n\
    \        (void)t;\n        check(b == 0 || b == 1);\n        queue[b].push_back(i);\n\
    \    }\n    for (auto &q : queue)\n        std::stable_sort(q.begin(), q.end(),\n\
    \                         [&](int l, int r) { return arrival[l].first < arrival[r].first;\
    \ });\n    std::vector<U> finish(n);\n    int at[] = {0, 0};\n    int side = 0;\n\
    \    U tm = 0;\n    while (std::size_t(at[0]) < queue[0].size() || std::size_t(at[1])\
    \ < queue[1].size()) {\n        U next = ~U(0);\n        for (int b : {0, 1})\n\
    \            if (std::size_t(at[b]) < queue[b].size())\n                next =\
    \ std::min(next, arrival[queue[b][at[b]]].first);\n        tm = std::max(tm, next);\n\
    \        U end = add(tm, crossing);\n        for (int k = 0; k < capacity && std::size_t(at[side])\
    \ < queue[side].size() &&\n                        arrival[queue[side][at[side]]].first\
    \ <= tm;\n             ++k)\n            finish[queue[side][at[side]++]] = end;\n\
    \        side ^= 1;\n        tm = end;\n    }\n    return finish;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoBankFerryQueue.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoBankFerryQueue.hpp
layout: document
title: "\u5BB9\u91CF\u30FB\u6642\u523B\u4ED8\u304D\u4E8C\u3064\u306EFIFO\u5217\u306E\
  \u4EA4\u4E92\u79FB\u9001\u306E\u5230\u7740\u6642\u523B"
---

## 問題

両岸の車の到着時刻、定員と片道時間に対し、船の規則を適用した各車の対岸到着時刻を求める。

## API

`two_bank_ferry_queue(arrival,capacity,crossing)` は元の車番号順の対岸到着時刻を返す。

左岸0から出発。同岸で待つ車を先着順に積み、対岸だけに車がいれば空で移動。両方空なら次の到着まで待つ。時刻は64ビット、超過は例外。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

待機終了・出航・到着の各時点で両岸の先頭が次のイベントを決める。空荷の渡航の直後には必ず有客便がある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoBankFerryQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=two_bank_ferry_queue(std::vector<std::pair<std::uint64_t,int>>{ {0,1} },2,5); assert(t[0]==10);
}
~~~
{% endraw %}
