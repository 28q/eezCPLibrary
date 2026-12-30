---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch10.cpp
    title: tests/sequence_transport/batch10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReturningWorkerDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReturningWorkerDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReturningWorkerDispatch.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReturningWorkerDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReturningWorkerDispatch.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ReturningWorkerDispatch.hpp\"\
    \n#include <functional>\n#include <numeric>\n#include <queue>\n#include <utility>\n\
    namespace eez::daily {\nstruct ReturningWorkerRequest {\n    std::uint64_t time,\
    \ amount, away_duration;\n};\nstruct ReturningWorkerPlan {\n    std::vector<std::uint64_t>\
    \ received;\n    std::vector<int> recipient;\n};\n// Deliver each arriving load\
    \ to the lowest-numbered available worker, who then becomes unavailable.\ninline\
    \ ReturningWorkerPlan returning_worker_dispatch(int workers,\n               \
    \                                      std::span<const ReturningWorkerRequest>\
    \ requests) {\n    using namespace transport_detail;\n    check(workers >= 0);\n\
    \    for (std::size_t i = 1; i < requests.size(); ++i)\n        check(requests[i\
    \ - 1].time <= requests[i].time);\n    std::vector<int> ready(workers);\n    std::iota(ready.begin(),\
    \ ready.end(), 0);\n    std::priority_queue<int, std::vector<int>, std::greater<int>>\
    \ available(std::greater<int>{},\n                                           \
    \                                 std::move(ready));\n    using Event = std::pair<U,\
    \ int>;\n    std::priority_queue<Event, std::vector<Event>, std::greater<Event>>\
    \ returning;\n    ReturningWorkerPlan out{std::vector<U>(workers), {}};\n    out.recipient.reserve(requests.size());\n\
    \    for (auto [t, amount, d] : requests) {\n        while (!returning.empty()\
    \ && returning.top().first <= t) {\n            available.push(returning.top().second);\n\
    \            returning.pop();\n        }\n        if (available.empty()) {\n \
    \           out.recipient.push_back(-1);\n            continue;\n        }\n \
    \       int v = available.top();\n        available.pop();\n        out.received[v]\
    \ = add(out.received[v], amount);\n        out.recipient.push_back(v);\n     \
    \   // A return beyond all representable request times cannot affect any future\
    \ assignment.\n        if (d <= ~U(0) - t)\n            returning.emplace(t +\
    \ d, v);\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReturningWorkerDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReturningWorkerDispatch.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <numeric>\n\
    #include <queue>\n#include <utility>\nnamespace eez::daily {\nstruct ReturningWorkerRequest\
    \ {\n    std::uint64_t time, amount, away_duration;\n};\nstruct ReturningWorkerPlan\
    \ {\n    std::vector<std::uint64_t> received;\n    std::vector<int> recipient;\n\
    };\n// Deliver each arriving load to the lowest-numbered available worker, who\
    \ then becomes unavailable.\ninline ReturningWorkerPlan returning_worker_dispatch(int\
    \ workers,\n                                                     std::span<const\
    \ ReturningWorkerRequest> requests) {\n    using namespace transport_detail;\n\
    \    check(workers >= 0);\n    for (std::size_t i = 1; i < requests.size(); ++i)\n\
    \        check(requests[i - 1].time <= requests[i].time);\n    std::vector<int>\
    \ ready(workers);\n    std::iota(ready.begin(), ready.end(), 0);\n    std::priority_queue<int,\
    \ std::vector<int>, std::greater<int>> available(std::greater<int>{},\n      \
    \                                                                      std::move(ready));\n\
    \    using Event = std::pair<U, int>;\n    std::priority_queue<Event, std::vector<Event>,\
    \ std::greater<Event>> returning;\n    ReturningWorkerPlan out{std::vector<U>(workers),\
    \ {}};\n    out.recipient.reserve(requests.size());\n    for (auto [t, amount,\
    \ d] : requests) {\n        while (!returning.empty() && returning.top().first\
    \ <= t) {\n            available.push(returning.top().second);\n            returning.pop();\n\
    \        }\n        if (available.empty()) {\n            out.recipient.push_back(-1);\n\
    \            continue;\n        }\n        int v = available.top();\n        available.pop();\n\
    \        out.received[v] = add(out.received[v], amount);\n        out.recipient.push_back(v);\n\
    \        // A return beyond all representable request times cannot affect any\
    \ future assignment.\n        if (d <= ~U(0) - t)\n            returning.emplace(t\
    \ + d, v);\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ReturningWorkerDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:43:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReturningWorkerDispatch.hpp
layout: document
title: "\u96E2\u5E2D\u6642\u9593\u4ED8\u304D\u6700\u5C0F\u756A\u53F7\u306E\u7A7A\u304D\
  \u51E6\u7406\u5668\u3078\u306E\u9010\u6B21\u5272\u5F53"
---

## 問題

荷の到着時刻・数量・受取人の離席時間の列が与えられる。
荷が到着したら、その時点で空いている最小番号の作業者1人に渡す。
受取人は指定時間だけ離席して復帰する。空いている人がいなければその荷を渡さない。
各作業者が受け取る数量を求める。

## API

`returning_worker_dispatch(workers,requests)` は作業者ごとの受領合計 `received` と
各荷の受取人 `recipient` を返す。渡せなかった荷の受取人は −1。

- 作業者番号は0始まり。全員初めは空いている。
- 荷は時刻非降順。同一時刻では入力順に処理する。
- 復帰は同時刻の荷の受領より先。離席時間0も可。
- 時刻・数量は非負64ビット。将来の復帰時刻が64ビット域を越えた人は以後の入力では復帰しない。
- 受領合計が64ビット域を超えると `overflow_error`。

## 計算量

作業者数を $N$、荷の数を $M$ とする。
時間 $O(N+M\log(N+2))$、領域 $O(N+M)$。

## なぜ正しいか

空いている作業者の最小番号と、離席中の最早復帰時刻を2個のヒープで管理する。
各到着時刻までの復帰を全て処理すれば、空いている集合はその時刻の実際の集合に一致する。
そこで最小番号を選び、次の復帰を登録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReturningWorkerDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ReturningWorkerRequest> r{ {0,3,2},{1,4,1},{2,5,0} };
    auto p=returning_worker_dispatch(2,r);
    assert(p.received==std::vector<std::uint64_t>({8,4}));
    assert(p.recipient==std::vector<int>({0,1,0}));
}
~~~
{% endraw %}
